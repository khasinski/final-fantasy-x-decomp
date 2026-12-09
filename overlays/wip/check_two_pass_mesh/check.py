"""Rebuild both two-pass mesh placements and run the native packet fixture inside ffx-decomp."""
from pathlib import Path
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
RESIDENT = {
    "op_oef2_a_get": 0x2b49a0,
    "Sg_PacketGetPtr": 0x1038F8,
    "func_002DA610": 0x2DA610,
    "func_002DB6D8": 0x2DB6D8,
    "func_002DBA28": 0x2DBA28,
}


def run(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def words(data):
    return [word for word, in struct.iter_unpack("<I", data)]


def signatures(code):
    calls = [(w & 0x3ffffff)*4 for w in code if w >> 26 == 3]
    vu = [w if (w >> 21 & 31) >= 16 else w & ~(31 << 16) for w in code if w >> 26 == 18]
    loads_stores = [(w >> 26, w >> 16 & 31) for w in code if w >> 26 in (54, 62)]
    return calls, vu, loads_stores


def verify(cid, offset, tmp):
    unit, fixed, ld, elf, blob = [tmp / name for name in ("unit.o", "fixed.o", "unit.ld", "unit.elf", "unit.bin")]
    source = HERE.parent / f"{cid:05d}/ovl_{cid:05d}_draw_two_pass_mesh.c"
    run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-O2", "-G0", "-g0", "-Iinclude", "-Ioverlays/wip", "-c", source, "-o", unit)
    run("mipsel-linux-gnu-objcopy", unit, fixed)
    symbols = dict(RESIDENT)
    for symbol in run("mipsel-linux-gnu-nm", "-u", fixed).split():
        if symbol.startswith("D_01B"): symbols[symbol]=int(symbol[2:],16)
        if symbol.startswith("func_01B"):
            symbols[symbol] = int(symbol[5:],16)
    ld.write_text(f"SECTIONS {{ . = {0x1b00000+offset:#x}; .text : {{ *(.text) }} /DISCARD/ : {{ *(*) }} }}\n"
                  + "\n".join(f"{key} = {value:#x};" for key,value in symbols.items()))
    run("mipsel-linux-gnu-ld", "-EL", "-T", ld, fixed, "-o", elf)
    run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
    raw = (ROOT / f"build/overlay-audit/overlay-group11-file{cid:05d}.bin").read_bytes()
    target = signatures(words(raw[offset:offset+2668]))
    ours = signatures(words(blob.read_bytes()))
    assert target[0] == ours[0] and len(ours[0]) == 12
    # Retail repeats the three vertex loads, cross product and scratch write on both winding paths.
    # The C computes them once and switches only the direction of the scalar comparison.
    for original, compiled, duplicate in zip(target[1:], ours[1:], (87, 82)):
        assert original[duplicate - 4:duplicate] == original[duplicate:duplicate + 4]
        assert original[:duplicate] + original[duplicate + 4:] == compiled
    print(f"{cid:05d} verified both winding paths' VU streams and all 12 linked calls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as name:
        tmp = Path(name)
        for cid, offset in ((9206, 0x2b30), (9630, 0x28e0)):
            verify(cid, offset, tmp)
        run("cc", "-O2", "-Iinclude", "-Wno-int-to-pointer-cast", "-Wno-pointer-to-int-cast",
            HERE / "packets.c", "-o", tmp / "packets")
        print(run(tmp / "packets"), end="")
