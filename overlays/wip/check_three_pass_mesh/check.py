"""Rebuild the two three-pass mesh renderers and run the native packet fixture inside ffx-decomp."""
from pathlib import Path
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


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
    source = HERE.parent.parent / f"group11/{cid:05d}/ovl_{cid:05d}_draw_three_pass_mesh.c"
    run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-O2", "-G0", "-g0", "-Iinclude","-Ioverlays", "-c", source, "-o", unit)
    run("mipsel-linux-gnu-objcopy", unit, fixed)
    symbols = {"op_oef2_a_get":0x2b49a0}
    for symbol in run("mipsel-linux-gnu-nm", "-u", fixed).split():
        if symbol.startswith("D_"): symbols[symbol]=int(symbol[2:],16)
        if symbol.startswith("func_"):
            symbols[symbol] = int(symbol[5:],16)
    ld.write_text(f"SECTIONS {{ . = {0x1b00000+offset:#x}; .text : {{ *(.text) }} /DISCARD/ : {{ *(*) }} }}\n"
                  + "\n".join(f"{key} = {value:#x};" for key,value in symbols.items()))
    run("mipsel-linux-gnu-ld", "-EL", "-T", ld, fixed, "-o", elf)
    run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
    raw = (ROOT / f"build/overlay-audit/overlay-group11-file{cid:05d}.bin").read_bytes()
    retail=words(raw[offset:offset+3320])
    rebuilt=words(blob.read_bytes())
    target=signatures(retail)
    ours=signatures(rebuilt)
    assert tuple(map(len, target)) == (18, 87, 78)
    assert target == ours
    print(f"{cid:05d} matched all 18 linked calls, 87 COP2 operations and 78 vector memory operations")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as name:
        tmp = Path(name)
        for cid, offset in ((9206, 0x1a90), (9630, 0x1840)):
            verify(cid, offset, tmp)
        for cid in (9206, 9630):
            flags = ["-DTEST_09630"] if cid == 9630 else []
            run("cc", "-O2", "-Iinclude", "-Wno-int-to-pointer-cast", "-Wno-pointer-to-int-cast",
                *flags, HERE / "packets.c", "-o", tmp / "packets")
            print(f"{cid:05d}: {run(tmp / 'packets')}", end="")
