"""Experimental PAL links. The matching linker script and outputs stay untouched."""
from dataclasses import replace
import hashlib
import json
from pathlib import Path
import struct
import subprocess

from tools.ee_elf import LAYOUTS, align, pack
from tools.port_units import HI16, J26, LO16, R32, signed, word
from tools.status_sections import symbols
from tools.targets import REGISTRY
from tools.verify_target import CROSS, sections

OUT = Path("build/shift")
PAL = LAYOUTS["pal"]
INSERT = 0x1000c8
DELTA = 0x100
SHIFTS = {"shifted": DELTA, "shift-140": 0x140, "shift-2000": 0x2000}
FONT = 0x17a600
DATA = PAL.sections()[".data"][0]
PROBE = """\
.set noreorder
.section .text.probe,"ax",@progbits
.globl pal_shift_probe
.type pal_shift_probe,@function
pal_shift_probe:
    jr $31
     addiu $2, $0, 1
.size pal_shift_probe, .-pal_shift_probe
.space {padding}
"""


def script(original, insert, move_gp):
    def edit(old, new):
        nonlocal original
        if original.count(old) != 1:
            raise ValueError(f"PAL script changed at {old}")
        original = original.replace(old, new)

    if insert:
        crt = "build/src/sdk/crt0.S.o(.text)"
        edit(crt, crt + f"\n        build/shift/probe-{insert:x}.o(.text.probe)")
    # Keep the 12-byte gap after sqrtf, without resetting the location counter.
    edit(". = 0x2e9828 - 0x100000;", ". += 12;")
    for addr in (0x300500, 0x568f00, 0x578e00, 0x57c680, 0x57cb80):
        edit(f". = {addr:#x};", ". = ALIGN(128);")
    if not move_gp:
        edit("_gp = . + 0x7ff0;", "_gp = 0x00584670;")
    return original


def displacement(address, growth):
    """yiPrintf ends at 0x17a540. The next input is the 256-aligned font."""
    if INSERT <= address < FONT:
        return growth
    suffix = align(0x17a540 + growth, 256) - FONT
    if FONT <= address < 0x100000 + PAL.text:
        return suffix
    if DATA <= address <= 0x57cc00 + PAL.bss:
        return align(0x100000 + PAL.text + suffix + 24) - DATA
    return 0


def check_pair(high, low, moved_high, moved_low, growth):
    """Reconstruct a linked address with a signed low half, including the carry."""
    address = (((high & 0xffff) << 16) + signed(low)) & 0xffffffff
    expected = address + displacement(address, growth)
    hi = (high & 0xffff0000) | (((expected + 0x8000) >> 16) & 0xffff)
    lo = (low & 0xffff0000) | (expected & 0xffff)
    if (moved_high, moved_low) != (hi, lo):
        raise ValueError(f"Incorrect HI16/LO16 for {address:#x}, expected {expected:#x}")


def verify_growth(control, raw, growth):
    before = sections(control)
    after = sections(raw)
    values = {n: v for n, v, _, info, _ in symbols(raw) if info >> 4 == 1}
    for n, addr, _, info, index in symbols(control):
        if info >> 4 == 1:
            delta = displacement(addr, growth)
            if delta and index == 0xfff1:
                raise ValueError(f"{n}: absolute binding in moving range")
            if values[n] != addr + delta:
                raise ValueError(f"{n}: inconsistent symbol movement")
    # Check every absolute word and direct jump, including fixed external targets.
    # HI16 changes count actual opcode fields affected by signed low-half carries.
    counts = dict(words=0, jumps=0, high_changes=0, high_pairs=0)
    for sec in PAL.sections():
        base, data = before[sec]
        start, shifted = after[sec]
        expected = bytearray(data) if sec != ".text" else None
        # Preserve REL order. Several highs may share the next low, even
        # across branches where a linear register scan sees another LUI.
        pending = []
        for site, info in struct.iter_unpack("<II", before.get(".rel" + sec, (0, b""))[1]):
            old = word(data, site - base)
            new = word(shifted, site + displacement(site, growth) - start)
            kind = info & 255
            if kind == HI16:
                counts["high_changes"] += int(old != new)
                pending.append((info >> 8, old, new))
            if kind == LO16:
                for symbol, high, moved in pending:
                    if symbol != info >> 8:
                        raise ValueError(f"Unpaired HI16 before {site:#x}")
                    check_pair(high, old, moved, new, growth)
                    counts["high_pairs"] += 1
                pending.clear()
            if kind in (R32, J26):
                counts["words" if kind == R32 else "jumps"] += 1
                addr = old if kind == R32 else (old & 0x3ffffff) << 2
                delta = displacement(addr, growth)
                if new != old + (delta if kind == R32 else delta >> 2):
                    raise ValueError(f"Incorrect relocation at {site:#x}")
                if expected is not None:
                    struct.pack_into("<I", expected, site - base, old + delta)
        if pending:
            raise ValueError(f"{sec}: missing LO16")
        if expected is not None and shifted != expected:
            raise ValueError(f"{sec}: unexpected bytes outside relocation fields")
    return counts


def link(name, insert, move_gp):
    source = Path("config/SCES_504.90.link.ld").read_text()
    path = OUT / name
    ld = path.with_suffix(".ld")
    derived = script(source, insert, move_gp)
    ld.write_text(derived)
    output = path.with_suffix(".elf")
    subprocess.run([CROSS + "ld", "-EL", "-e", "func_00100008", "--emit-relocs", "-T", ld,
                    "-T", "build/pal_data.ld", "-Map", path.with_suffix(".map"),
                    "--no-check-sections", "-o", output], check=True)
    raw = output.read_bytes()
    linked = sections(raw)
    layout = replace(PAL, text=PAL.text + displacement(FONT, insert))
    parts = {}
    for section, (address, size) in layout.sections().items():
        start, data = linked[section]
        if start != address or len(data) < size or any(data[size:]):
            raise ValueError(f"{section}: unexpected address, size or padding")
        parts[section] = data[:size]
    names = {n: a for n, a, _, _, _ in symbols(raw)}
    if insert and names["pal_shift_probe"] != INSERT:
        raise ValueError("Wrong injection point")
    data_delta = displacement(DATA, insert)
    if (names["g_CdDecodeWork"] != 0x57cb80 + data_delta
            or names["g_EeBssEnd"] != 0x57cc00 + PAL.bss + data_delta):
        raise ValueError("Unexpected BSS bounds")
    if move_gp and names["_gp"] != names["g_GpValue"]:
        raise ValueError("Linker and crt0 disagree on GP")
    if not move_gp:
        # pack() always derives reginfo from .lit4. Only inspect the ld output here.
        print(f"{name}: gp {names['_gp']:#x}, startup {names['g_GpValue']:#x}")
        return
    image = pack(layout, parts)
    if not insert and (hashlib.sha256(image).hexdigest() != REGISTRY["pal"]["elf_sha256"]
                       or image != Path("build/targets/pal/ee.elf").read_bytes()):
        raise ValueError("Zero-growth control does not reproduce PAL")
    checks = verify_growth((OUT / "control.elf").read_bytes(), raw, insert) if insert else {}
    (OUT / (name + ".packed.elf")).write_bytes(image)
    print(f"{name}: entry {struct.unpack_from('<I', image, 24)[0]:#x}, gp {names['_gp']:#x}, "
          f"startup {names['g_GpValue']:#x}, packed sha256 {hashlib.sha256(image).hexdigest()}")
    return dict(inserted=insert, text_delta=layout.text - PAL.text, data_delta=data_delta,
                sha256=hashlib.sha256(image).hexdigest(),
                scene=hex(names["g_TkSceneActive"]), frame=hex(names["g_SgFrameCount"]), **checks)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    manifest = OUT / "links.json"
    manifest.unlink(missing_ok=True)
    results = {"control": link("control", 0, True)}
    for name, growth in SHIFTS.items():
        probe = PROBE.format(padding=growth - 8)
        subprocess.run([CROSS + "as", "-EL", "-march=r5900", "-mabi=eabi", "-G0",
                        "-no-pad-sections", "-o", OUT / f"probe-{growth:x}.o", "-"],
                       input=probe.encode(), check=True)
        if growth == DELTA:
            link("fixed-gp", growth, False)
        results[name] = link(name, growth, True)
    manifest.write_text(json.dumps(results, indent=2) + "\n")


if __name__ == "__main__":
    main()
