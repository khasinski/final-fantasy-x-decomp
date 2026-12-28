"""Reassemble PAL policy functions and check their fixed placements on the other EE programs."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import tempfile

from tools.port_functions import find_function
from tools.port_units import locate, read_object, relocate, source_units, unit_source, write_json
from tools.targets import REGISTRY, inputs, load_reference, resolve
from tools.verify_target import CC, CROSS, sections

LAYOUTS = Path("config/hasm_targets")
# These three functions branch to labels inside one another. Keep the
# scheduler together so ee-as can resolve those PC-relative branches.
SCHEDULER = ("task_entry_asm", "task_run_asm", "task_wait")
JP_MOVIE = {"SaMovFillBlackMacroblock", "SaMovClearMacroblock"}
JP_DECODERS = {"sa_meth01dec", "sa_meth02dec", "sa_meth01dec_split", "sa_meth02dec_split"}
ENVELOPE = {"Sg_EnvelopeVtexWeight8", "Sg_EnvelopeVtexWeight16", "Sg_EnvelopeNormWeight16"}


def sources():
    policy = {row.split()[0] for row in Path("config/handwritten.txt").read_text().splitlines()
              if row.strip() and not row.startswith("#")}
    result = {}
    for unit in source_units({}):
        if unit == "sdk/libkernl/tty":
            continue  # The EE verifier already assembles the kernel service wrappers.
        source = unit_source(unit).read_text()
        for folder, name in re.findall(r'INCLUDE_HASM\("([^"]+)",\s*(\w+)\);', source):
            if name not in policy or name in result or folder != unit:
                raise ValueError(f"{unit}: unexpected policy function {name}")
            result[name] = Path("build/ee_hasm", folder, name + ".s")
    return result


def group_names(name):
    return SCHEDULER if name == SCHEDULER[0] else (name,)


def schedule_jp(name, text):
    """JP increments the destination pointer in the loop branch delay slot."""
    lines = text.splitlines()
    changes = 0
    for i, line in enumerate(lines):
        if i < 4 or i + 1 == len(lines) or not re.search(r'\bnop\s*$', lines[i+1]):
            continue
        if name in JP_MOVIE and re.search(r'\bbnez\s+\$8,', line):
            if not (re.search(r'daddiu\s+\$8, \$8, -0x1$', lines[i-2])
                    and re.search(r'daddiu\s+\$4, \$4, 0x', lines[i-1])):
                raise ValueError(f"{name}: unexpected movie loop")
            # Issue the decrement immediately after the final store.
            first = i - 2
            while first and re.search(r'\bnop\s*$', lines[first-1]):
                first -= 1
            dec, advance = lines[i-2:i]
            lines[first:i+2] = [dec, *lines[first:i-2], lines[i+1], line, advance]
        elif (name in JP_DECODERS and re.search(r'\bbnez\s+\$(?:15|25),', line)
              and re.search(r'\baddiu\s+\$5, \$5, 0x1$', lines[i-1])):
            lines[i+1], lines[i-1] = lines[i-1], lines[i+1]
        else:
            continue
        changes += 1
    if changes != (2 if name in {"SaMovFillBlackMacroblock", "sa_meth01dec", "sa_meth02dec"} else 1):
        raise ValueError(f"{name}: unexpected number of JP loop variants")
    return "\n".join(lines) + "\n"


def weight_literals(reference, key):
    """Check all three GP-relative normalization factors, including the repeated 16-bit scale."""
    gp, = struct.unpack_from("<I", reference[".reginfo"][1], 20)
    base, data = reference[".lit4"]
    displacement = -0x7b58 if key == "opm" else -0x7c98
    pos = gp + displacement - base
    expected = struct.pack("<3f", 0.0039215684, 0.0001, 0.0001)
    if pos < 0 or data[pos:pos+12] != expected:
        raise ValueError(f"{key}: changed envelope weight constants")
    return displacement


def assemble(work, variant="pal"):
    paths = sources()
    missing = [p for p in paths.values() if not p.is_file()]
    if missing:
        raise ValueError(f"Run make split on PAL first. Missing {missing[0]}")

    def build(name):
        text = "\n".join(paths[s].read_text() for s in group_names(name))
        if variant == "jp":
            text = schedule_jp(name, text)
        if variant == "opm":
            def rebase(m):
                return f"{int(m[1], 0) + 0x140:#x}($28)"
            text, count = re.subn(r'(-0x7C9[048])\(\$28\)', rebase, text)
            if count != 1:
                raise ValueError(f"{name}: missing weight literal")
        # A jump within a routine must remain relative to this copy.
        text = re.sub(r'\balabel\s+(\w+)', r'alabel \1, local', text)
        program = '.include "include/ee_labels.inc"\n.set noat\n.set noreorder\n.text\n' + text
        obj = work / (name + ".o")
        subprocess.run([CC, "-c", "-x", "assembler", "-G0", "-o", obj, "-"],
                       input=program, text=True, check=True)
        subprocess.run([CROSS + "objcopy", obj, obj], check=True)

    names = sorted({"jp": JP_MOVIE | JP_DECODERS, "opm": ENVELOPE}.get(
        variant, paths.keys() - set(SCHEDULER[1:])))
    with ThreadPoolExecutor(8) as pool:
        list(pool.map(build, names))
    return read_groups(work, names)


def read_groups(work, names):
    groups = {}
    for name in names:
        obj = read_object((work / (name + ".o")).read_bytes(), partial=True)
        if set(obj.sizes) != set(group_names(name)) or obj.extras:
            raise ValueError(f"{name}: unexpected assembly sections or symbols")
        end = 0
        for symbol in group_names(name):
            if obj.definitions[symbol] != end:
                raise ValueError(f"{name}: unexpected internal alignment")
            end += obj.sizes[symbol]
        if end > len(obj.text) or any(obj.text[end:]) or any(i >= end for i, _, _ in obj.relocations):
            raise ValueError(f"{name}: code outside the sized symbols")
        obj.text = obj.text[:end]
        obj.definitions = {n: obj.definitions[n] for n in obj.sizes}
        groups[name] = obj
    return groups


def pal_symbols():
    return {n: int(a, 0) for n, a, _ in
            (line.split() for line in Path("config/funcs.txt").read_text().splitlines())}


def discover(groups, reference, known):
    """Infer a layout only during porting. Never infer addresses during verification."""
    pal = pal_symbols()
    addresses = known.copy()
    starts = {}
    while True:
        count = len(starts)
        for name, obj in groups.items():
            if name in starts:
                continue
            try:
                if name in addresses:
                    entry, values = find_function(obj, reference, addresses[name])
                elif name.endswith("_split_check_end") and name.removesuffix("_check_end") in starts:
                    decoder = name.removesuffix("_check_end")
                    start = int(starts[decoder], 0) + len(groups[decoder].text)
                    entry, values = find_function(obj, reference, start)
                elif len(obj.text) >= 32:
                    entry, values = locate(obj, reference)
                else:
                    # Tiny stubs require an adjacent located function.
                    guesses = {addresses[n] + pal[name] - pal[n] for n in addresses.keys() & pal.keys()
                               if abs(pal[name] - pal[n]) <= 0x58}
                    if len(guesses) != 1:
                        continue
                    entry, values = find_function(obj, reference, guesses.pop())
            except ValueError:
                continue
            if any(n in addresses and addresses[n] != v for n, v in values.items()):
                continue
            starts[name] = entry["start"]
            addresses.update(values)
        if count == len(starts):
            break
    defined = {n for name in starts for n in groups[name].definitions}
    referenced = {s for name in starts for _, _, s in groups[name].relocations if s != ".text"}
    return dict(starts=starts, symbols={s: hex(addresses[s]) for s in sorted(referenced - defined)})


def text_gaps(section, ranges):
    """Partition unused .text without assuming that runs of zeros are padding."""
    base, data = section
    end = base
    gaps = []
    for start, stop, name in sorted(ranges):
        if start < end:
            raise ValueError(f"{name}: overlapping text at {start:#x}")
        if start >= stop or stop > base + len(data):
            raise ValueError(f"{name}: invalid .text range")
        if start > end:
            gaps.append((end, start))
        end = stop
    if end < base + len(data):
        gaps.append((end, base + len(data)))
    return [dict(start=hex(lo), bytes=hi-lo, all_zero=not any(data[lo-base:hi-base]))
            for lo, hi in gaps]


def linked_text(progress, linked):
    """Read the actual GNU ld output, in the same order as the EE link script."""
    for i, item in enumerate(progress["ranges"]):
        if item["section"] != ".text":
            continue
        start, data = linked.get(f".part{i}", (None, b""))
        if start != int(item["start"], 0) or len(data) != item["bytes"]:
            raise ValueError(f"{item['unit']}: missing or shifted EE link output")
        yield start, data, item["unit"]


def build_text(parts):
    """Combine linked code and embedded data using the EE archive layout."""
    out = bytearray()
    previous = None
    for start, data, unit in sorted(parts):
        end = 0x100000 + len(out)
        if unit == "game/yi/yiDebugText":
            alignment = 256  # 8x8 font
        elif unit == "sdk/libkernl/tty":
            alignment = 64
        elif unit == "sdk/libgraph/libgraph_2E9828" and previous in (
                "sdk/newlib/libm/math/wf_sqrt", "game/tk/demo_disc"):
            # The demo launcher sits between libm and libgraph in preview builds.
            alignment = 8
            end += 8 if previous == "game/tk/demo_disc" else 12
        else:
            alignment = 8 if end % 8 and start % 8 == 0 else 4
        if not data or start != ((end + alignment - 1) & -alignment):
            raise ValueError(f"{unit}: unexpected .text boundary at {start:#x}")
        out.extend(bytes(start - 0x100000 - len(out)))
        out.extend(data)
        previous = unit
    return bytes(out)


def verify(groups, reference, layout, known, occupied, *, parts=None):
    """Link solely from assembly objects and pinned addresses, then compare and exclude overlaps."""
    base, data = reference[".text"]
    symbols = known.copy()
    functions = {}
    ranges = []
    for name, start in layout["starts"].items():
        obj = groups[name]
        addr = int(start, 0)
        if addr % 4 or addr < base or addr + len(obj.text) > base + len(data):
            raise ValueError(f"{name}: invalid .text location")
        ranges.append((addr, addr + len(obj.text), name))
        for symbol, offset in obj.definitions.items():
            if symbols.setdefault(symbol, addr + offset) != addr + offset:
                raise ValueError(f"{symbol}: conflicting EE address")
            functions[symbol] = hex(addr + offset)
    for n, value in layout["symbols"].items():
        if symbols.setdefault(n, int(value, 0)) != int(value, 0):
            raise ValueError(f"{n}: conflicting external")
    gaps = text_gaps(reference[".text"], ranges + occupied)
    for start, stop, name in ranges:
        obj = groups[name]
        linked = relocate(obj.text, obj.relocations, {**symbols, ".text": start})
        if data[start-base:stop-base] != linked:
            raise ValueError(f"{name}: assembly mismatch at {start:#x}")
        if parts is not None:
            parts.append((start, linked, name))
    result = dict(functions=functions, checked_bytes=sum(end-start for start, end, _ in ranges))
    if occupied:
        result.update(unchecked_bytes=sum(g["bytes"] for g in gaps), gaps=gaps)
    return result


def run(key, groups, port=False, apply=False):
    spec = REGISTRY[key]
    reference = sections(load_reference(key, spec)[0])
    weight_literals(reference, key)
    path = LAYOUTS / (spec.get("layout", key) + ".json")
    folder = Path("build/targets") / key
    folder.mkdir(exist_ok=True, parents=True)
    output = folder / "hasm.json"
    binary = folder / "ee.text.bin"
    if not port:
        output.unlink(missing_ok=True)
        binary.unlink(missing_ok=True)
        if spec.get("full_image"):
            (folder / "image.json").unlink(missing_ok=True)
            (folder / "ee.elf").unlink(missing_ok=True)
    parts = None
    if key == "pal":
        known, occupied = pal_symbols(), []
    else:
        progress = json.loads((folder / "progress.json").read_text())
        if progress["target"] != key or progress["sha256"] != spec["elf_sha256"]:
            raise ValueError(f"{key}: stale EE report")
        ee = json.loads(Path("config/targets", path.name).read_text())
        symbols = {**ee["symbols"], **progress.get("text_objects", {}), **progress["functions"]}
        known = {n: int(v, 0) for n, v in symbols.items()}
        occupied = [(int(r["start"], 0), int(r["start"], 0) + r["bytes"], r["unit"])
                    for r in progress["ranges"] if r["section"] == ".text"]
        if (not occupied or sum(b-a for a, b, _ in occupied) != progress["checked_text_bytes"]
                or progress["text_bytes"] != len(reference[".text"][1])):
            raise ValueError(f"{key}: inconsistent EE coverage")
        if spec.get("full_text") and not port:
            parts = list(linked_text(progress, sections((folder / "units.elf").read_bytes())))
    if port:
        if spec.get("layout", key) != key:
            raise ValueError("Port the primary release of this layout")
        layout = discover(groups, reference, known)
    else:
        layout = json.loads(path.read_text())
        if set(layout["starts"]) != groups.keys():
            raise ValueError(f"{key}: assembly layout does not cover the policy groups")
    report = verify(groups, reference, layout, known, occupied, parts=parts)
    if parts is not None:
        image = build_text(parts)
        if reference[".text"] != (0x100000, image):
            raise ValueError(f"{key}: rebuilt .text differs from the original")
        report["full_text"] = dict(bytes=len(image), sha256=hashlib.sha256(image).hexdigest(),
                                   padding_bytes=report["unchecked_bytes"])
        report["padding"], report["gaps"] = report["gaps"], []
        report["unchecked_bytes"] = 0
        binary.write_bytes(image)
        print(f"{key}: MATCH complete EE .text ({len(image):,} bytes including alignment)")
    if key == "pal" and set(report["functions"]) != set(sources()):
        raise ValueError("Incomplete PAL assembly control")
    if port:
        if apply:
            if path.exists():
                old = json.loads(path.read_text())
                if not old["starts"].items() <= layout["starts"].items():
                    raise ValueError(f"{key}: removed or moved an existing assembly function")
            path.parent.mkdir(exist_ok=True)
            write_json(path, layout)
        else:
            write_json(folder / "hasm-proposed.json", layout)
            output = folder / "hasm-preview.json"
    write_json(output, dict(target=key, sha256=spec["elf_sha256"], **report))
    if not port and spec.get("full_image"):
        from tools.target_image import build_image
        build_image(key)
    print(f"{key}: {len(report['functions'])} PAL assembly functions, {report['checked_bytes']:,} bytes",
          flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("verify", "verify-all", "port"))
    parser.add_argument("target", nargs="?", choices=REGISTRY)
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()
    if args.action == "verify-all":
        keys = [k for k, s in REGISTRY.items() if "elf_sha256" in s and any(p.exists() for p in inputs(k, s))]
    elif args.target:
        key, spec = resolve(args.target)
        if "elf_sha256" not in spec:
            parser.error("Unverified release")
        keys = [key]
    else:
        parser.error("Specify a release")
    with tempfile.TemporaryDirectory() as tmp:
        groups = assemble(Path(tmp))
        if "pal" not in keys:
            run("pal", groups)
        for key in keys:
            variants = assemble(Path(tmp), key) if key in ("jp", "opm") else {}
            run(key, {**groups, **variants}, args.action == "port", args.apply)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as exc:
        raise SystemExit(str(exc))
