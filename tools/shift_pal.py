"""Experimental PAL links. The matching linker script and outputs stay untouched."""
from dataclasses import replace
import hashlib
from pathlib import Path
import struct
import subprocess

from tools.ee_elf import LAYOUTS, pack
from tools.status_sections import symbols
from tools.targets import REGISTRY
from tools.verify_target import CROSS, sections

OUT = Path("build/shift")
PAL = LAYOUTS["pal"]
INSERT = 0x1000c8
DELTA = 0x100
PROBE = """\
.set noreorder
.section .text.probe,"ax",@progbits
.globl pal_shift_probe
.type pal_shift_probe,@function
pal_shift_probe:
    jr $31
     addiu $2, $0, 1
.size pal_shift_probe, .-pal_shift_probe
.space 248
"""


def script(original, insert, move_gp):
    def edit(old, new):
        nonlocal original
        if original.count(old) != 1:
            raise ValueError(f"PAL script changed at {old}")
        original = original.replace(old, new)

    if insert:
        crt = "build/src/sdk/crt0.S.o(.text)"
        edit(crt, crt + "\n        build/shift/probe.o(.text.probe)")
    # Keep the 12-byte gap after sqrtf, without resetting the location counter.
    edit(". = 0x2e9828 - 0x100000;", ". += 12;")
    for addr in (0x300500, 0x568f00, 0x578e00, 0x57c680, 0x57cb80):
        edit(f". = {addr:#x};", ". = ALIGN(128);")
    if move_gp:
        edit("_gp = 0x00584670;", "_gp = . + 0x7ff0;")
    return original


def link(name, insert, move_gp):
    source = Path("config/SCES_504.90.link.ld").read_text()
    path = OUT / name
    ld = path.with_suffix(".ld")
    derived = script(source, insert, move_gp)
    if name == "pc-flag":
        derived += "\ng_FFXPcFlag = ADDR(.rodata) + 0xd579;\n"
    ld.write_text(derived)
    output = path.with_suffix(".elf")
    subprocess.run([CROSS + "ld", "-EL", "-e", "func_00100008", "--emit-relocs", "-T", ld,
                    "-T", "build/pal_data.ld", "-Map", path.with_suffix(".map"),
                    "--no-check-sections", "-o", output], check=True)
    raw = output.read_bytes()
    linked = sections(raw)
    layout = replace(PAL, text=PAL.text + (DELTA if insert else 0))
    parts = {}
    for section, (address, size) in layout.sections().items():
        start, data = linked[section]
        if start != address or len(data) < size or any(data[size:]):
            raise ValueError(f"{section}: unexpected address, size or padding")
        parts[section] = data[:size]
    names = {n: a for n, a, _, _, _ in symbols(raw)}
    if insert and names["pal_shift_probe"] != INSERT:
        raise ValueError("Wrong injection point")
    if names["g_CdDecodeWork"] != 0x57cb80 + (DELTA if insert else 0):
        raise ValueError("Unexpected BSS position")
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
    (OUT / (name + ".packed.elf")).write_bytes(image)
    print(f"{name}: entry {struct.unpack_from('<I', image, 24)[0]:#x}, gp {names['_gp']:#x}, "
          f"startup {names['g_GpValue']:#x}, packed sha256 {hashlib.sha256(image).hexdigest()}")


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    subprocess.run([CROSS + "as", "-EL", "-march=r5900", "-mabi=eabi", "-G0",
                    "-no-pad-sections", "-o", OUT / "probe.o", "-"], input=PROBE.encode(), check=True)
    link("control", False, True)
    link("fixed-gp", True, False)
    link("shifted", True, True)
    link("pc-flag", True, True)


if __name__ == "__main__":
    main()
