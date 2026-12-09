"""Instruction Levenshtein for linked controller code, using the project's fc relocation rules."""

from collections import defaultdict
from pathlib import Path
import re
import struct
import subprocess

from placements import BASE


def mask(word):
    op = word >> 26
    if op in (2, 3):
        return word & 0xFC000000
    mem = (32, 33, 35, 36, 37, 39, 40, 41, 43, 49, 55, 57, 63)
    if op in mem and (word >> 21) & 31 == 29:
        return word
    return word & 0xFFFF0000 if op in (*mem, 9, 15) else word


def distance(target, candidate, relocated):
    """Bit-vector Levenshtein with a position-specific equality mask for relocated words."""
    exact = defaultdict(int)
    rel = defaultdict(int)
    for i, word in enumerate(candidate):
        if i in relocated:
            rel[mask(word)] |= 1 << i
        else:
            exact[word] |= 1 << i
    last = 1 << (len(candidate) - 1)
    positive, negative = -1, 0
    score = len(candidate)
    for word in target:
        equal = exact[word] | rel[mask(word)]
        vertical = equal | negative
        horizontal = (((equal & positive) + positive) ^ positive) | equal
        up = negative | ~(horizontal | positive)
        down = positive & horizontal
        score += bool(up & last) - bool(down & last)
        up = (up << 1) | 1
        negative = up & vertical
        positive = (down << 1) | ~(vertical | up)
    return score


def report(d, cid, entry, target, external):
    def cmd(*args):
        return subprocess.check_output(args, text=True)

    obj = d / "fixed.o"
    name = f"func_{BASE + entry:08X}"
    symbols = cmd("mipsel-linux-gnu-nm", "-S", obj)
    offset, size = (
        int(value, 16)
        for value in re.search(rf"(?m)^(\w+) (\w+) T {name}$", symbols).groups()
    )
    vma = BASE + entry - offset
    script = d / "fc.ld"
    script.write_text(
        f"SECTIONS {{ .text {vma:#x} : SUBALIGN(4) {{ *(.text) }} .rodata : {{ *(.rodata*) }} /DISCARD/ : {{ *(*) }} }}\n"
        + "\n".join(f"{key} = {value:#x};" for key, value in external.items())
    )
    elf, raw = d / "fc.elf", d / "fc.bin"
    cmd("mipsel-linux-gnu-ld", "-T", script, "-EL", obj, "-o", elf)
    linked = cmd("mipsel-linux-gnu-nm", "-S", elf)
    start = int(re.search(rf"(?m)^(\w+) \w+ T {name}$", linked)[1], 16)
    assert start == BASE + entry, (cid, hex(start), hex(BASE + entry))
    cmd("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, raw)
    # The TU consists exclusively of the controller and its static C helpers.
    # Exclude trailing section alignment after the final function.
    text = raw.read_bytes()[: offset + size]
    assert len(text) == offset + size
    code = [w for (w,) in struct.iter_unpack("<I", text)]
    rels = cmd("mipsel-linux-gnu-objdump", "-r", "-j", ".text", obj)
    indexes = {
        int(i, 16) // 4 for i in re.findall(r"(?m)^([a-fA-F0-9]+)\s+R_MIPS_", rels)
    }
    first = offset // 4
    retail = [w for (w,) in struct.iter_unpack("<I", target)]
    print(
        f"{cid:05} linked FC {distance(retail, code, indexes)} "
        f"(retail {len(retail)}, C text {len(code)} instructions including helpers); "
        f"entry symbol FC {distance(retail, code[first:], {i - first for i in indexes if i >= first})} "
        f"({len(code) - first} instructions)"
    )
