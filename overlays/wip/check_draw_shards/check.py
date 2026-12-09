"""Rebuild and compare both shard draw placements inside the ffx-decomp toolchain container."""

from pathlib import Path
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
RESIDENT = {
    "Sg_PacketGetPtr": 0x1038F8,
    "func_002DA610": 0x2DA610,
    "func_002DB6D8": 0x2DB6D8,
    "func_002DBA28": 0x2DBA28,
}


def run(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def words(data):
    return [word for (word,) in struct.iter_unpack("<I", data)]


def signatures(code):
    calls = [(w & 0x3FFFFFF) * 4 for w in code if w >> 26 == 3]
    vu = [w if (w >> 21 & 31) >= 16 else w & ~(31 << 16) for w in code if w >> 26 == 18]
    loads_stores = [(w >> 26, w >> 16 & 31) for w in code if w >> 26 in (54, 62)]
    return calls, vu, loads_stores


def disassemble(blob, address):
    import re

    listing = run(
        "mipsel-linux-gnu-objdump",
        "-z",
        "-D",
        "-b",
        "binary",
        "-mmips:5900",
        "-EL",
        "--adjust-vma=" + hex(address),
        blob,
    )
    return {
        int(a, 16): (op, args.split(",") if args else [])
        for a, op, args in re.findall(
            r"(?m)^\s*([0-9a-f]+):\s+[0-9a-f]{8}[ \t]+(\S+)[ \t]*([^\n]*)", listing
        )
    }


def verify(cid, offset, tmp):
    unit, fixed, ld, elf, blob = [
        tmp / name for name in ("unit.o", "fixed.o", "unit.ld", "unit.elf", "unit.bin")
    ]
    source = HERE.parent / f"{cid:05d}/ovl_{cid:05d}_draw_shards.c"
    run(
        "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc",
        "-O2",
        "-G0",
        "-g0",
        "-Iinclude",
        "-Ioverlays/wip",
        "-c",
        source,
        "-o",
        unit,
    )
    run("mipsel-linux-gnu-objcopy", unit, fixed)
    symbols = dict(RESIDENT)
    for symbol in run("mipsel-linux-gnu-nm", "-u", fixed).split():
        if symbol.startswith("D_01B"):
            symbols[symbol] = int(symbol[2:], 16)
        if symbol.startswith("func_01B"):
            symbols[symbol] = int(symbol[5:], 16)
    ld.write_text(
        f"SECTIONS {{ . = {0x1B00000 + offset:#x}; .text : {{ *(.text) }} /DISCARD/ : {{ *(*) }} }}\n"
        + "\n".join(f"{key} = {value:#x};" for key, value in symbols.items())
    )
    run("mipsel-linux-gnu-ld", "-EL", "-T", ld, fixed, "-o", elf)
    run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
    raw = (ROOT / f"build/overlay-audit/overlay-group11-file{cid:05d}.bin").read_bytes()
    target = signatures(words(raw[offset : offset + 2464]))
    ours = signatures(words(blob.read_bytes()))
    assert (
        target == ours
        and len(target[0]) == 12
        and len(target[1]) == 107
        and len(target[2]) == 58
    )
    original = tmp / "original.bin"
    original.write_bytes(raw[offset : offset + 2464])
    from packet_trace import exercise

    exercise(
        cid,
        disassemble(original, 0x1B00000 + offset),
        disassemble(blob, 0x1B00000 + offset),
    )


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as name:
        tmp = Path(name)
        for cid, offset in ((9209, 0x15B0), (9650, 0x10C0)):
            verify(cid, offset, tmp)
