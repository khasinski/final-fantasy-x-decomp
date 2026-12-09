"""Rebuild both height-band mesh placements and run the native packet fixture inside ffx-decomp."""
from pathlib import Path
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
RESIDENT = {
    "Ch_TextureLoadImage": 0x10D4A0,
    "func_0010D4D8": 0x10D4D8,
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


def verify_helpers(raw, projection, height):
    project = words(raw[projection:projection + 0x9c])
    # a3 is the point count. The three outputs use t2 for fog, t0 for
    # world coordinates and a2 for projected coordinates including 1/w.
    for index, word in {
        0x00: 0x00e0102d, 0x54: 0xad470000, 0x68: 0xf91d0000,
        0x78: 0xf8de0000, 0x80: 0x20a50010, 0x84: 0x20c60010,
        0x88: 0x21080010, 0x90: 0x214a0004,
    }.items():
        assert project[index // 4] == word
    getter = words(raw[height:height + 0x48])
    calls = signatures(getter)[0]
    assert calls[1:] == [0x1109b0, 0x1107c8]  # Ch_GetFixHeight and Ch_GetScaleY
    # Both receive the same character. The return is their float product.
    assert getter[0x1c // 4:0x34 // 4] == [
        0x0c04426c, 0x0200202d, 0x46000506,
        0x0c0441f2, 0x0200202d, 0x4600a002,
    ]


def verify(cid, offset, tmp):
    unit, fixed, ld, elf, blob = [tmp / name for name in ("unit.o", "fixed.o", "unit.ld", "unit.elf", "unit.bin")]
    source = HERE.parent / f"{cid:05d}/ovl_{cid:05d}_draw_height_band_mesh.c"
    run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-O2", "-G0", "-g0", "-Iinclude", "-Ioverlays", "-Ioverlays/wip", "-c", source, "-o", unit)
    run("mipsel-linux-gnu-objcopy", unit, fixed)
    symbols = dict(RESIDENT)
    for symbol in run("mipsel-linux-gnu-nm", "-u", fixed).split():
        if symbol.startswith("func_01B"):
            symbols[symbol] = int(symbol[5:], 16)
    ld.write_text(f"SECTIONS {{ . = {0x1b00000+offset:#x}; .text : {{ *(.text) }} /DISCARD/ : {{ *(*) }} }}\n"
                  + "\n".join(f"{key} = {value:#x};" for key,value in symbols.items()))
    run("mipsel-linux-gnu-ld", "-EL", "-T", ld, fixed, "-o", elf)
    run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
    raw = (ROOT / f"build/overlay-audit/overlay-group11-file{cid:05d}.bin").read_bytes()
    projection, height = (0x4e8, 0x2080) if cid == 9096 else (0x4d0, 0x1fc0)
    verify_helpers(raw, projection, height)
    target = signatures(words(raw[offset:offset+3512]))
    ours = signatures(words(blob.read_bytes()))
    assert len(target[0]) == 23 and len(target[1]) == 194
    assert ours[0] == target[0], (ours[0],target[0])
    assert target[1] == ours[1]
    assert [x for x in target[2] if x != (62,28)] == [x for x in ours[2] if x != (62,28)]
    assert target[2].count((62,28)) == 9 and ours[2].count((62,28)) == 6
    print(f"{cid:05d} matched 23 call targets and 194 VU operations")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as name:
        tmp = Path(name)
        verify(9096,0x588,tmp)
        verify(9108,0x570,tmp)
        run("cc","-O2","-Wno-int-to-pointer-cast","-Wno-pointer-to-int-cast","-Iinclude","-Ioverlays","-Ioverlays/wip", HERE/"packets.c","-o",tmp/"packets")
        print(run(tmp/"packets"),end="")
