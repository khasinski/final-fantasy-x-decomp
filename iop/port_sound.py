"""Discover and verify fixed layouts for earlier IOPSOUND drivers.

Run in the build image as python3 -B -m iop.port_sound <IRX> to regenerate
a layout. Normal verification never searches for new addresses.
"""
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import re
import subprocess
import tempfile

from iop import verify_iopsound as sound
from iop import irx as packer
from tools.port_units import candidates, read_object, resolve_relocations, write_json
from tools.verify_target import sections

LAYOUTS = sound.IOP_DIR / "layouts"
PAL_RODATA = sound.PAL_RODATA
# The 0x136 calls go straight to libsd. Later drivers wrap these services
# in game code. Keep the shared source names and link to the assembled stubs.
JP_TRANSFER_IMPORTS = {
    "func_00FC2C": "imp_libsd_17",
    "func_00FD60": "imp_libsd_18",
    "func_00FE3C": "imp_libsd_19",
    "func_00FDF4": "imp_libsd_26",
}


def compile_objects(units, work, stdio=(), *, version):
    def compile_one(unit):
        flags = [*unit.get("cflags", ["-O2"]), "-DIOP_SOUND_EARLY", f"-DIOP_SOUND_VERSION={version}"]
        if unit["name"] in stdio:
            flags.append("-Dimp_sysmem_14=imp_stdio_4")
        return unit["name"], sound._compile_object(dict(unit, cflags=flags), work, PAL_RODATA)

    with ThreadPoolExecutor(max_workers=6) as pool:
        return dict(pool.map(compile_one, units))


def relocation_map(irx, start, size):
    return {pos - start: kind for pos, kind in irx.rel_text if start <= pos < start + size}


def discover(irx, units, objects):
    """Match complete object code, including every relocation type and offset."""
    imports = {s["name"]: s["addr"] for s in irx.import_stubs}
    options = {}
    for unit in units:
        name = unit["name"]
        obj = read_object(objects[name].read_bytes(), partial=True)
        relocs = {off: kind for off, kind, _ in obj.relocations}
        choices = {}
        for start, data in candidates(obj, (0, irx.text[:irx.code_end])):
            if relocs != relocation_map(irx, start, len(data)):
                continue
            try:
                syms = resolve_relocations(obj, start, data, 0)
            except ValueError:
                continue
            del syms[".text"]
            # The beta has both printf imports. Its choice varies by unit.
            use_stdio = "imp_stdio_4" in imports and syms.get("imp_sysmem_14") == imports["imp_stdio_4"]
            if use_stdio:
                syms["imp_stdio_4"] = syms.pop("imp_sysmem_14")
            if all(imports.get(n) == a for n, a in syms.items() if n.startswith("imp_")):
                choices[start] = syms, use_stdio, obj
        if choices:
            options[name] = choices

    # Short wrappers can have identical code after masking their JAL. Reject
    # candidates whose callee contradicts a uniquely placed definition.
    known = {}
    for choices in options.values():
        if len(choices) == 1:
            symbols, _, obj = next(iter(choices.values()))
            known.update({name: symbols[name] for name in obj.definitions})
    for name, choices in options.items():
        if len(choices) > 1:
            options[name] = {addr: info for addr, info in choices.items()
                             if all(known.get(s, value) == value for s, value in info[0].items())}

    # Also disambiguate wrappers bracketed by unique matches that have
    # both moved by the same amount.
    starts = {u["name"]: u["text_start"] for u in units}
    ordered = sorted(units, key=lambda u: u["text_start"])
    anchors = [i for i, u in enumerate(ordered) if len(options.get(u["name"], {})) == 1]
    for i, j in zip(anchors, anchors[1:]):
        if i + 1 == j:
            continue
        left, right = ordered[i]["name"], ordered[j]["name"]
        delta = next(iter(options[left])) - starts[left]
        if next(iter(options[right])) - starts[right] != delta:
            continue
        middle = [u["name"] for u in ordered[i+1:j]]
        if all(starts[n] + delta in options.get(n, {}) for n in middle):
            for n in middle:
                addr = starts[n] + delta
                options[n] = {addr: options[n][addr]}

    matches = {}
    code_bytes = 0
    values = {}
    defined = set(imports)
    stdio = []
    for name, choices in options.items():
        if len(choices) != 1:
            continue
        start, (symbols, use_stdio, obj) = next(iter(choices.items()))
        for sym, addr in symbols.items():
            if values.setdefault(sym, addr) != addr:
                raise ValueError(f"{name}: conflicting symbol {sym}")
        defined.update(obj.definitions)
        matches[name] = hex(start)
        code_bytes += len(obj.text)
        if use_stdio:
            stdio.append(name)
    return dict(sha256=hashlib.sha256(irx.raw).hexdigest(),
                code_bytes=code_bytes, units=matches, stdio=sorted(stdio),
                symbols={n: hex(a) for n, a in sorted(values.items()) if n not in defined})


def compare_ranges(text, linked, ranges):
    """Return true for a complete match, allowing only zero alignment padding."""
    end = 0
    complete = True
    for section, name, addr, size in ranges:
        if linked.get(section) != (addr, text[addr:addr+size]):
            raise ValueError(f"{name}: IOPSOUND mismatch at {addr:#x}")
        if addr != end:
            if addr != ((end + 15) & ~15):
                complete = False
            elif any(text[end:addr]):
                raise ValueError("IOPSOUND alignment padding mismatch")
        end = addr + size
    return complete and end == len(text)


def verify_layout(irx, layout, objects, work):
    """Link the selected objects together. Missing code stays outside coverage."""
    if layout["sha256"] != hashlib.sha256(irx.raw).hexdigest():
        raise ValueError("IOPSOUND layout hash mismatch")
    if not layout["units"] or not set(layout["stdio"]) <= layout["units"].keys():
        raise ValueError("Invalid IOPSOUND layout")
    imports = sound._assemble_imports(work, irx.iopmod["version"])
    if imports != irx.text[irx.code_end:]:
        raise ValueError("IOPSOUND SDK import table mismatch")
    # The symbols in imports.o are definitions. External addresses supply
    # only unresolved data and functions outside the selected units.
    lines = ["SECTIONS {"]
    ranges = []
    end = 0
    count = 0
    for name, start in sorted(layout["units"].items(), key=lambda e: int(e[1], 0)):
        addr = int(start, 0)
        obj = objects[name]
        parsed = read_object(obj.read_bytes(), partial=True)
        size = len(parsed.text)
        if not size or addr % 4 or addr < end or addr + size > irx.code_end:
            raise ValueError(f"{name}: invalid or overlapping code range")
        expected = relocation_map(irx, addr, size)
        if {off: kind for off, kind, _ in parsed.relocations} != expected:
            raise ValueError(f"{name}: IOP relocation mismatch")
        section = f".part{len(ranges)}"
        lines.append(f"  {section} {addr:#x} : SUBALIGN(4) {{ {obj}(.text) }}")
        ranges.append((section, name, addr, size))
        end = addr + size
        count += len(parsed.definitions)
    code = sum(size for _, _, _, size in ranges)
    if code != layout["code_bytes"]:
        raise ValueError("IOPSOUND compiled code size changed")
    # Full builds align the assembled SDK tables after the last C unit.
    # Discovery can also check partial layouts that lack the final unit.
    import_start = (end + 15) & -16 if "iop_015c94" in layout["units"] else irx.code_end
    lines += [f"  .imports {import_start:#x} : {{ {work}/imports.o(.text) }}", "  /DISCARD/ : { *(*) }", "}"]
    imports_by_name = {s["name"]: s["addr"] for s in irx.import_stubs}
    aliases = JP_TRANSFER_IMPORTS if irx.iopmod["version"] == 0x136 else {}
    for sym, addr in layout["symbols"].items():
        if not re.fullmatch(r"[a-zA-Z_]\w*", sym) or sym.startswith("imp_"):
            raise ValueError(f"Bad external symbol {sym}")
        if sym in aliases:
            target = aliases[sym]
            if imports_by_name.get(target) != int(addr, 0):
                raise ValueError(f"{sym}: expected direct call to {target}")
        else:
            target = hex(int(addr, 0))
        lines.append(f"PROVIDE({sym} = {target});")
    script, output = work / "driver.ld", work / "driver.elf"
    script.write_text("\n".join(lines) + "\n")
    subprocess.run(["mipsel-linux-gnu-ld", "-EL", "-T", script, "-o", output], check=True)
    linked = sections(output.read_bytes())
    ranges.append((".imports", "imports", import_start, len(imports)))
    if compare_ranges(irx.text, linked, ranges):
        print(f"MATCH: complete IOPSOUND.IRX .text ({len(irx.text):,} B, including {len(imports)} B SDK import tables).")
        rebuilt = bytearray(import_start + len(imports))
        for section, _, addr, size in ranges:
            rebuilt[addr:addr+size] = linked[section][1]
        ordered = [(addr, objects[name]) for _, name, addr, _ in ranges[:-1]]
        symbols = {name: int(value, 0) for name, value in layout["symbols"].items()}
        packer.verify(packer.build(irx.iopmod["version"], rebuilt, ordered, symbols), irx.raw)
        return irx.code_end
    print(f"IOPSOUND {irx.iopmod['version']:#x}: {len(ranges)-1} C units, {count} functions, "
          f"{code:,}/{irx.code_end:,} code bytes, {len(imports)} SDK import bytes. Partial check.")
    return code


def run(irx, units, *, regenerate=False):
    from tools.targets import REGISTRY

    version = irx.iopmod["version"]
    path = LAYOUTS / f"{version:03x}.json"
    digest = hashlib.sha256(irx.raw).hexdigest()
    if version >= 0x214 or digest not in {s.get("sound_sha256") for s in REGISTRY.values()}:
        raise ValueError("Expected a registered pre-0x214 IOPSOUND driver")
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        if regenerate:
            objects = compile_objects(units, work, version=version)
            layout = discover(irx, units, objects)
            overrides = [u for u in units if u["name"] in layout["stdio"]]
            objects.update(compile_objects(overrides, work, layout["stdio"], version=version))
        else:
            layout = json.loads(path.read_bytes())
            selected = [u for u in units if u["name"] in layout["units"]]
            objects = compile_objects(selected, work, layout["stdio"], version=version)
        verified = verify_layout(irx, layout, objects, work)
        if not regenerate and verified != irx.code_end:
            raise ValueError("Incomplete IOPSOUND layout, whole-file verification required")
        if regenerate:
            if path.exists():
                previous = json.loads(path.read_bytes())
                if (previous["sha256"] != digest or previous["code_bytes"] > layout["code_bytes"]
                        or not previous["units"].keys() <= layout["units"].keys()):
                    raise ValueError("Refusing to overwrite an unrelated layout or lose verified code")
            path.parent.mkdir(exist_ok=True)
            write_json(path, layout)


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("irx", type=Path)
    args = parser.parse_args()
    run(sound.IrxImage(args.irx), sound.load_units(), regenerate=True)
