#!/usr/bin/env python3
"""Read PAL group 0x11 contracts from audit binaries and overlay_map's functions.json.

Print JSON. Use --container 9047 for one image, or --all for the full index.
Addresses are EE virtual addresses. No game bytes are exported.
"""
import argparse
import json
import re
import runpy
import struct
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x01B00000
AUDIT = ROOT / "build/overlay-audit"
MAP = ROOT / "build/overlay-map/functions.json"


def words(data, offset, count):
    return struct.unpack_from(f"<{count}I", data, offset)


def target(addr, funcs):
    f = funcs[addr]
    return {"address": hex(addr), "source": f["source"], "size": f["size"]}


def load_images():
    # A C unit can be renamed or merged without changing the function map.
    # Resolve each address against today's verifier manifest.
    verifier = runpy.run_path(str(ROOT / "overlays/verify_overlays.py"))
    ranges = defaultdict(list)
    for unit in verifier["OVERLAY_UNITS"]:
        for layout in verifier["unit_layouts"](unit):
            ranges[layout["cid"]].append((layout["text_start"], layout["text_end"], unit["src"]))
    for spans in ranges.values():
        spans.sort()
    images = defaultdict(dict)
    for f in json.loads(MAP.read_text())["functions"]:
        cid = f["container"]
        addr = BASE + f["offset"]
        # A standalone stub can also be inside a larger unit. As in
        # overlay_map.analyze, use the first enclosing range in sorted order.
        src = next((s for lo, hi, s in ranges[cid] if lo <= addr and addr + f["size"] <= hi), None)
        if not src:
            raise ValueError(f"{cid:05d}: no manifest unit for {addr:#x}")
        images[cid][addr] = dict(size=f["size"], source=src, signature=f["hash_res"])
    return images


def body(data, funcs, addr):
    return words(data, addr - BASE, funcs[addr]["size"] // 4)


def calls(code):
    return [((w & 0x3FFFFFF) << 2) for w in code if w >> 26 == 3]


def ego_descriptors(data, funcs):
    prefix = data[:min(funcs) - BASE]
    names = {}
    for match in re.finditer(rb"Eg[od]\w+\x00", prefix):
        pos = match.start()
        if pos % 4 == 0 and match.end() <= pos + 16 and not any(prefix[match.end():pos + 16]):
            names[BASE + pos] = match.group()[:-1].decode("ascii")

    result = {}
    for addr, name in names.items():
        count, link = words(data, addr - BASE + 16, 2)
        if count > 3 or name in result:
            raise ValueError(f"unexpected descriptor {name} at {addr:#x}")
        # EgoBs2 points into its own padding, outside the set of named records.
        if name == "EgoBs2" and link == addr + 28 and words(data, link - BASE, 1) == (0,):
            parent = None
        else:
            parent = names[link] if link else None
        methods = words(data, addr - BASE + 24, count)
        result[name] = dict(address=hex(addr), link=hex(link), parent=parent,
                            methods=[target(a, funcs) for a in methods])
    return result


def resources(data, text_end):
    # A tag alone also occurs inside graphics data. Check the directory
    # structure and bounds before treating a match as a resource.
    pattern = re.compile(bytes(12) + rb"...\x50(?=[\x31\x32]|\x00{4}\x60\x00{3})", re.S)
    packs = []
    standalone = []
    for m in pattern.finditer(data, text_end):
        p = m.start() + 16
        end = p + (words(data, p - 4, 1)[0] & 0xFFFFFF) * 16
        if p % 16 or end > len(data) or end < p + 0x20:
            continue
        if data[p] in (0x31, 0x32):
            # HeapCfg, followed by one 16-byte record per part.
            count, parts = struct.unpack_from("<HH", data, p + 4)
            a, b, c, d = words(data, p + 16, 4)
            if count == parts and 0x20 + 16 * parts == a < b < c < d < end - p:
                standalone.append(dict(address=hex(BASE + p), parts=parts, b0=hex(data[p])))
            continue
        if end < p + 0xC0:
            continue
        off = words(data, p, 16)
        reloc = p + off[15]
        if off[15] % 16 or not p + 96 <= reloc <= end - 96:
            continue
        count = struct.unpack_from("<16H", data, p + 64)
        item = dict(address=hex(BASE + p), relocation=hex(BASE + reloc),
                    counts={str(j): n for j, n in enumerate(count) if n})
        if count[1]:
            table = reloc + words(data, reloc + 4, 1)[0]
            if count[1] != 1 or not reloc + 96 <= table <= end - 4:
                raise ValueError("unexpected OEF2 object table")
            entry = reloc + words(data, table, 1)[0]
            if not table + 4 <= entry < end:
                raise ValueError("invalid OEF2 object offset")
            item["object0"] = hex(BASE + entry)
        packs.append(item)
    return packs, standalone


def camera(data, addr, packs):
    if not addr:
        return "absent"
    if any(int(r["address"], 16) == addr for r in packs):
        return "points_to_oef2"
    p = addr - BASE
    sections, script, requests, end = words(data, p, 4)
    if (sections, script) != (3, 16) or not script < requests < end <= len(data) - p:
        raise ValueError(f"unknown +0x1c layout at {addr:#x}")
    if words(data, p - 16, 4) != (0, 0, 0, 0x50000000 + end // 16):
        raise ValueError("camera tag disagrees with section end")
    return "atel"


def task_phases(data, funcs, gate):
    # Exact PAL sequence. Load base into v1 and the two callbacks into
    # a0 and v0, then store v0 at +0x10 and a0 at +0x0c.
    for j in range(len(gate) - 7):
        if (gate[j:j + 4] == (0x3C0301B0, 0x3C0401B0, 0x3C0201B0, 0x24630000)
                and gate[j + 4] >> 16 == 0x2442 and gate[j + 5] >> 16 == 0x2484
                and gate[j + 6:j + 8] == (0xAC620010, 0xAC64000C)):
            after, before = (BASE + (w & 0xFFFF) - ((w & 0x8000) << 1)
                             for w in gate[j + 4:j + 6])
            break
    else:
        raise ValueError("missing callback replacement")

    # The group argument is set in each jal delay slot.
    runner, = set(calls(body(data, funcs, before))) & set(calls(body(data, funcs, after)))
    for addr, expected in [(before, [0x24040001]), (after, [0x202D, 0x24040002])]:
        code = body(data, funcs, addr)
        jal = 0x0C000000 | (runner >> 2)
        if [code[k + 1] for k, w in enumerate(code[:-1]) if w == jal] != expected:
            raise ValueError(f"unexpected task groups at {addr:#x}")
    return dict(process0=target(before, funcs), process1=target(after, funcs),
                runner=target(runner, funcs))


def opcode_table(data, funcs):
    # Find the increasing pointer run independently of TU boundaries.
    prefix = words(data, 0, (min(funcs) - BASE) // 4)
    run = []
    for pos, addr in enumerate(prefix):
        if addr in funcs:
            if run and addr <= run[-1]:
                run.clear()
            run.append(addr)
        else:
            if len(run) == 53 and not addr:
                return dict(address=hex(BASE + 4 * (pos - len(run))),
                            handlers=[target(a, funcs) for a in run])
            run.clear()


def inspect(data, funcs):
    h = words(data, 0, 32)
    start = calls(body(data, funcs, h[0]))
    late = body(data, funcs, h[4])
    last = max(funcs)
    packs, standalone = resources(data, last - BASE + funcs[last]["size"])
    if not packs:
        raise ValueError("no packed OEF2 directory")
    row = dict(functions=len(funcs), camera=camera(data, h[7], packs),
               slot1c=hex(h[7]), oef2=packs,
               vectors={hex(4 * j): target(a, funcs) for j, a in enumerate(h[:16]) if j != 7 and a})
    if standalone:
        if len(standalone) != 1 or any("8" in pack["counts"] for pack in packs):
            raise ValueError("unexpected particle directory layout")
        row["family"] = "standalone PPP"
        row["particle"] = standalone[0]
    elif 0x296CB8 in start and 0x294CD8 in calls(late):
        row["family"] = "Opus"
        row["split_fixups"] = 0x2B4630 in start
        row["extension"] = {hex(4 * j): target(h[j], funcs) for j in (*range(16, 26), 29)}
        for name, ptr, count in (("draw", h[30], 3), ("commands", h[31], (h[30] - h[31]) // 4)):
            if not 0 < count <= 256:
                raise ValueError("invalid Opus table span")
            row[name] = [target(a, funcs) if a else None for a in words(data, ptr - BASE, count)]
    elif not any(h[8:15]):
        row["family"] = "Ego"
        row["descriptors"] = ego_descriptors(data, funcs)
        if "EgoNode" not in row["descriptors"]:
            raise ValueError("missing EgoNode")
    elif h[8] and not any(h[9:15]):
        row["family"] = "sparse"
        row["tt"] = all(s in data for s in (b"tt_scene_init", b"tt_scene_close"))
    elif h[2] == h[3]:
        row["family"] = "task"
        row["active"] = task_phases(data, funcs, late)
        vm = opcode_table(data, funcs)
        if vm:
            row["vm"] = vm
    elif 0x19FC00 in start and 0x19FE58 in calls(late):
        row["family"] = "RCEF"
    else:
        raise ValueError("unrecognized PAL overlay profile")
    return row


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--container", type=int)
    mode.add_argument("--all", action="store_true")
    args = parser.parse_args()
    if not MAP.exists():
        parser.error("run tools/audit_overlays.py and tools/overlay_map.py first")
    try:
        images = load_images()
    except (OSError, ValueError) as error:
        parser.error(str(error))
    if args.container is not None and args.container not in images:
        parser.error("container absent from function map")
    rows = {}
    for cid, funcs in sorted(images.items()):
        if args.container is not None and cid != args.container:
            continue
        try:
            data = (AUDIT / f"overlay-group11-file{cid:05d}.bin").read_bytes()
            rows[cid] = inspect(data, funcs)
        except (OSError, KeyError, ValueError, struct.error) as error:
            parser.error(f"{cid:05d}: {error}")
    if args.container is not None:
        result = rows[args.container]
    elif args.all:
        result = rows
    else:
        items = rows.values()
        classes = [(name, d) for r in items for name, d in r.get("descriptors", {}).items()]
        opus = Counter(tuple(images[i][a]["signature"] for a in sorted(images[i]))
                       for i, row in rows.items() if row["family"] == "Opus")
        result = dict(containers=len(rows), families=Counter(r["family"] for r in items),
                      cameras=Counter(r["camera"] for r in items),
                      oef2=sum(len(r["oef2"]) for r in items),
                      opus_code_groups=sorted(opus.values(), reverse=True),
                      vm53=sum("vm" in r for r in items), tt=sum(r.get("tt", False) for r in items),
                      split_fixups=sum(r.get("split_fixups", False) for r in items),
                      names=len({name for name, d in classes}), descriptors=len(classes),
                      methods=sum(len(d["methods"]) for name, d in classes))
    print(json.dumps(result, indent=None if args.all else 2))


if __name__ == "__main__":
    main()
