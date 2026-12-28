"""Measure the PAL growth experiment. All site inventories stay under build/shift."""
import argparse
from collections import Counter
import csv
import json
from pathlib import Path
import re
import struct
import tempfile

from tools import overlay_targets as ov
from tools import pointer_audit
from tools.overlay_map import LO_USERS, written_gpr
from tools.port_units import HI16, J26, LITERAL, LO16, R32, signed, word
from tools.shift_pal import DELTA, INSERT, OUT, PAL
from tools.target_image import pointer_sites
from tools.status_sections import symbols
from tools.verify_target import sections

TEXT_END = 0x100000 + PAL.text
END = 0x57cc00 + PAL.bss
ABS = 0xfff1
KINDS = {R32: "32", J26: "26", HI16: "HI16", LO16: "LO16", LITERAL: "LITERAL"}


def moves(address):
    return INSERT <= address <= END


def shift(address):
    return address + DELTA if moves(address) else address


def outcome(before, after):
    return "stale" if before == after else "moved" if after == before + DELTA else "other"


def jump(x):
    return (x & 0x3ffffff) << 2  # both EE and group 11 are in the first 256 MiB


def table(stream, header):
    row = csv.writer(stream, delimiter="\t", lineterminator="\n").writerow
    row(header.split())
    return row


def overlay_audit(objects):
    layout = json.loads(Path("config/overlay_targets/pal.json").read_bytes())
    groups = ov.placements(objects)
    bundle = Path("baserom/group11.zip")
    report = ov.verify("pal", groups, layout, ov.read_bundle(bundle))
    if ov.registered(report) != layout["expected"]:
        raise ValueError("Overlay coverage changed")

    counts, changed, targets, extra = Counter(), Counter(), Counter(), Counter()
    files, units, shared, sites = set(), set(), set(), set()
    with (OUT / "overlays.tsv").open("w") as stream:
        row = table(stream, "file offset kind symbol old_base new_base changed source jump_target")
        for number, data in ov.read_bundle(bundle):
            cid = layout["first"] + number
            seen = {}
            for entry in groups[number]:
                syms = {".text": ov.BASE + entry.offset, **entry.symbols}
                moved = {k: shift(v) for k, v in syms.items()}
                if moved == syms:
                    continue
                obj = entry.obj
                relocs = [obj.relocations] + [r for _, r in obj.extras.values()]
                for (start, new), refs in zip(ov.linked_parts(obj, moved), relocs, strict=True):
                    for off, kind, name in refs:
                        if moved[name] == syms[name]:
                            continue
                        pos = start + off
                        before, after = word(data, pos), word(new, off)
                        if pos in seen:
                            if seen[pos] != after:
                                raise ValueError(f"Conflicting rewrites {cid} at {pos:#x}")
                            extra["duplicate"] += 1
                            continue
                        seen[pos] = after
                        label = KINDS[kind]
                        if kind == J26:
                            label = {2: "j", 3: "jal"}[before >> 26]
                            if jump(after) != shift(jump(before)):
                                raise ValueError("Unexpected call addend")
                            targets[jump(before)] += 1
                            sites.add((entry.object_file, off))
                        counts[label] += 1
                        if before != after:
                            changed[label] += 1
                            files.add(cid)
                            units.add((cid, entry.offset))
                            shared.add(entry.object_file)
                        row([cid, hex(pos), label, name, hex(syms[name]), hex(moved[name]),
                             int(before != after), entry.src, hex(jump(before)) if kind == J26 else "-"])
            # Also check retail instruction ranges without trusting relocation coverage.
            end = ov.code_end(data)
            words = struct.unpack_from(f"<{end//4}I", data)
            for start, stop in ov.function_ranges(words, end)[2]:
                for form, high, pos, value in instructions(words, start, stop):
                    if form in ("jump", "pair") and pos not in seen:
                        extra["uncovered_" + form] += 1
                        row([cid, hex(pos), "uncovered_" + form, "-", hex(value),
                             hex(shift(value)), 0, "-", hex(value) if form == "jump" else "-"])
    return dict(control=ov.registered(report), objects=len(list(objects.glob("*.o"))),
                references=counts, changed=changed, extra=extra, changed_files=len(files),
                changed_units=len(units), changed_objects=len(shared), jump_sites_by_object=len(sites),
                destinations=len(targets), busiest={hex(k): v for k, v in targets.most_common(5)})


def relocations(parts, syms):
    result = {}
    for section in PAL.sections():
        raw = parts.get(".rel" + section, (0, b""))[1]
        for addr, info in struct.iter_unpack("<II", raw):
            name, value, _, _, index = syms[info >> 8]
            if addr in result:
                raise ValueError(f"Multiple relocations at {addr:#x}")
            result[addr] = (KINDS[info & 255], name, value, index == ABS)
    return result


def symbol_audit(old, new, refs):
    normal = {n: (a, d) for n, a, _, i, d in symbols(Path("build/SCES_504.90.elf").read_bytes())
              if i >> 4 == 1}
    totals, uses = Counter(), Counter()
    with (OUT / "relocs.tsv").open("w") as stream:
        row = table(stream, "site kind symbol symbol_address binding")
        for site, (kind, name, addr, absolute) in sorted(refs.items()):
            if absolute:
                uses[name] += 1
            row([hex(site), kind, name, hex(addr), "ABS" if absolute else "section"])
    with (OUT / "absolute.tsv").open("w") as stream:
        row = table(stream, "name normal shifted category relocations")
        for n, a, _, info, idx in sorted(old):
            if info >> 4 != 1:
                continue
            if normal[n][0] != a:
                raise ValueError(f"Control symbol changed: {n}")
            if idx != ABS:
                if new[n] != shift(a):
                    raise ValueError(f"Unexpected movement: {n}")
                totals["section_moved" if new[n] != a else "section_fixed"] += 1
            if normal[n][1] == ABS:
                label = ("gp" if n == "_gp" else "outside" if not moves(a)
                         else "text" if a < TEXT_END else "data_or_end")
                totals[label] += 1
                totals[label + "_refs"] += uses[n]
                totals[label + "_used"] += int(bool(uses[n]))
                row([n, hex(a), hex(new[n]), label, uses[n]])
    return totals


def evidence(names, data):
    annotations = dict(pointer_sites(Path("config/ee_data/pal_pointers.tsv")))
    tags = {a: "field_" + k for a, k in annotations.items()}
    templates = json.loads(Path("config/pal_callbacks.json").read_bytes())
    for base, slots in templates.items():
        for i, name in enumerate(slots):
            if name:
                site = int(base, 0) + 4*i
                if names[name] != word(data[1], site - data[0]):
                    raise ValueError(f"Incorrect callback at {site:#x}")
                tags.setdefault(site, "pal_callback")
    for path in sorted(Path("config/targets").glob("*.json")):
        for record in json.loads(path.read_bytes()).get("callback_tables", {}).values():
            base, start = record["pal"], record["first"]
            for i in range(start, start + record["count"]):
                if templates[base][i]:
                    site = int(base, 0) + 4*i
                    tags[site] = "shared_callback"
    for line in Path("config/newlib_sections.tsv").read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            unit, section, addr, size = line.split()
            for site in range(int(addr, 0), int(addr, 0) + int(size, 0), 4):
                tags.setdefault(site, "newlib")
    pattern = r"^ \.rodata\.cjt\d+\s+(0x\w+)\s+(0x\w+)\s+build/"
    for addr, size in re.findall(pattern, (OUT / "control.map").read_text(), re.M):
        base = int(addr, 16)
        for pos in range(base, base + int(size, 16), 4):
            tags[pos] = "switch"
    tags[0x578e04] = "vu_ref"
    return tags


def data_audit(old, new, refs, syms):
    names = {n: a for n, a, _, i, d in syms if i >> 4 == 1}
    tags = evidence(names, old[".data"])
    totals = Counter()
    with (OUT / "words.tsv").open("w") as stream:
        row = table(stream, "section site old new result relocation symbol evidence")
        for sec, (base, size) in PAL.sections().items():
            if sec == ".text":
                continue
            for off in range(0, size - 3, 4):
                site = base + off
                a = word(old[sec][1], off)
                b = word(new[sec][1], off)
                prefix = a & 0xff000000
                if prefix in (0x20000000, 0x30000000, 0x80000000, 0xa0000000) and moves(a - prefix):
                    totals[f"{sec} alias_candidate"] += 1
                    row([sec, hex(site), hex(a), hex(b), outcome(a, b), refs.get(site, ("raw",))[0],
                         "-", "alias_candidate"])
                    continue
                if not moves(a) and a == b:
                    continue
                kind, name, _, absolute = refs.get(site, ("raw", "-", 0, False))
                tag = tags.get(site, "candidate")
                if tag == "newlib" and kind == "raw":
                    tag = "candidate"
                if a != b and tag == "candidate":
                    raise ValueError(f"Unclassified data moved at {site:#x}")
                if tag != "candidate" and b != shift(a):
                    raise ValueError(f"Wrong {tag} at {site:#x}")
                if tag in ("switch", "field_func") and not INSERT <= a < TEXT_END:
                    raise ValueError(f"Expected code pointer at {site:#x}")
                if tag == "vu_ref" and a != base + 16:
                    raise ValueError("Unexpected VU REF tag")
                state = outcome(a, b) if moves(a) else "outside_changed"
                binding = "ABS" if absolute else kind
                totals[f"{sec} {state} {binding} {tag}"] += 1
                row([sec, hex(site), hex(a), hex(b), state, binding, name, tag])
    return totals


LOW = LO_USERS | {8, 24, 26, 27, 45, 54, 62}


def combine(high, low):
    base = (high & 0xffff) << 16
    return base | (low & 0xffff) if low >> 26 == 13 else (base + signed(low)) & 0xffffffff


def instructions(words, start, stop):
    """Linear LUI live ranges. Keep multiple uses, including a load into the base."""
    highs = {}
    unused = set()
    for pos in range(start, stop, 4):
        x = words[pos // 4]
        op, rs, rt = x >> 26, (x >> 21) & 31, (x >> 16) & 31
        if op in (2, 3) and moves(jump(x)):
            yield "jump", pos, pos, jump(x)
        if op in LOW:
            if rs == 28:
                yield "gp", pos, pos, signed(x)
            if rs in highs:
                hi = highs[rs]
                value = combine(words[hi // 4], x)
                if moves(value):
                    unused.discard(hi)
                    yield "pair", hi, pos, value
        highs.pop(written_gpr(x), None)
        if op == 15 and rt and (INSERT >> 16) <= (x & 0xffff) <= ((END + 0x8000) >> 16):
            highs[rt] = pos
            unused.add(pos)
    for pos in sorted(unused):
        yield "high_only", pos, pos, (words[pos // 4] & 0xffff) << 16


def text_audit(old, new, fixed, refs, syms, gp):
    asm = {line.split()[0] for line in Path("config/handwritten.txt").read_text().splitlines()
           if line.strip() and not line.startswith("#")}
    base, body = old[".text"]
    words = struct.unpack(f"<{len(body)//4}I", body)
    totals, seen = Counter(), set()
    with (OUT / "text.tsv").open("w") as stream, (OUT / "gp.tsv").open("w") as g:
        row = table(stream, "form origin function high_site site old new result high_reloc low_reloc symbol")
        gp_row = table(g, "function site relocation old fixed_gp_at_runtime shifted")
        for name, addr, size, info, index in sorted(syms, key=lambda x: x[1]):
            if info & 15 != 2 or index == ABS or not size:
                continue
            origin = "asm" if name in asm else "C"
            totals[origin] += 1
            for form, high, pos, value in instructions(words, addr-base, addr-base+size):
                hi, site = base + high, base + pos
                kind, sym, _, absolute = refs.get(site, ("-", "-", 0, False))
                x = word(new[".text"][1], shift(site) - base)
                upper = word(new[".text"][1], shift(hi) - base)
                if form == "pair":
                    seen.add(site)
                if form == "gp":
                    y = word(fixed[".text"][1], shift(site) - base)
                    before, wrong, after = gp + value, gp + DELTA + signed(y), gp + DELTA + signed(x)
                    totals[f"gp {kind} {outcome(before, after)}"] += 1
                    totals["fixed_gp_wrong"] += int(wrong != shift(before))
                    gp_row([name, hex(site), kind, hex(before), hex(wrong), hex(after)])
                    continue
                high_kind = refs.get(hi, ("-",))[0] if form != "jump" else "-"
                if form == "high_only":
                    result, after = "hint", (upper & 0xffff) << 16
                else:
                    after = jump(x) if form == "jump" else combine(upper, x)
                    result = outcome(value, after)
                binding = ("ABS" if absolute else "rel" if kind != "-" else
                           "high_reloc" if high_kind != "-" else "raw")
                totals[f"{form} {origin} {binding} {result}"] += 1
                row([form, origin, name, hex(hi), hex(site), hex(value), hex(after), result,
                     high_kind, kind, sym])
    totals["low_outside_pairs"] = sum(k == "LO16" and p not in seen for p, (k, *_) in refs.items())
    return totals


def resident():
    raw = (OUT / "control.elf").read_bytes()
    shifted = (OUT / "shifted.elf").read_bytes()
    old, new = sections(raw), sections(shifted)
    fixed = sections((OUT / "fixed-gp.elf").read_bytes())
    syms = list(symbols(raw))
    refs = relocations(old, syms)
    moved = {n: a for n, a, _, i, d in symbols(shifted) if i >> 4 == 1}
    return dict(symbols=symbol_audit(syms, moved, refs),
                relocations=Counter(k for k, *_ in refs.values()),
                text=text_audit(old, new, fixed, refs, syms, moved["_gp"] - DELTA),
                words=data_audit(old, new, refs, syms))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--resident-only", action="store_true", help="skip group 0x11 compilation")
    args = parser.parse_args()
    report = resident()
    pointer_audit.check_tables(pointer_audit.slots(OUT / "words.tsv"),
                               pointer_audit.catalogue(Path("config/funcs.txt")),
                               pointer_audit.instructions(sections((OUT / "control.elf").read_bytes())[".text"]))
    if not args.resident_only:
        with tempfile.TemporaryDirectory() as folder:
            objects = Path(folder)
            ov.compile_objects(objects, ["pal"])
            report["overlays"] = overlay_audit(objects)
    result = json.dumps(report, indent=2, sort_keys=True)
    (OUT / ("resident.json" if args.resident_only else "summary.json")).write_text(result + "\n")
    print(result)


if __name__ == "__main__":
    main()
