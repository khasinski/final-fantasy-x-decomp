"""Rebuild 09478:5138 and compare retail call and VU signatures, then run native packet cases in ffx-decomp."""
from pathlib import Path
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SOURCE = HERE.parent / "ovl_09478_draw_lit_entry.c"
SYMBOLS = {
    "Ch_TextureSetImageBase": 0x10D380,
    "Ch_TextureSetClutBase": 0x10D3A8,
    "Ch_TextureLoadImage": 0x10D4A0,
    "Sg_PacketGetPtr": 0x1038F8,
}


def run(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def signature(data):
    words = [word for word, in struct.iter_unpack("<I", data)]
    calls = [(word & 0x3ffffff) * 4 for word in words if word >> 26 == 3]
    # The allocator chooses the GPR on a COP2 transfer; VF/VI operands remain fixed.
    vu = [w if (w >> 21 & 31) >= 16 else w & ~(31 << 16) for w in words if w >> 26 == 18]
    vector_memory = [(w >> 26, w >> 16 & 31) for w in words if w >> 26 in (54, 62)]
    return calls, vu, vector_memory


def main():
    retail = (ROOT / "build/overlay-audit/overlay-group11-file09478.bin").read_bytes()
    target = signature(retail[0x5138:0x5a38])
    assert tuple(map(len, target)) == (16, 146, 91)
    with tempfile.TemporaryDirectory() as name:
        tmp = Path(name)
        unit, fixed, script, elf, blob = [tmp / n for n in ("unit.o", "fixed.o", "link.ld", "unit.elf", "unit.bin")]
        run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-g0", "-O2", "-G0", "-Iinclude", "-c", SOURCE, "-o", unit)
        run("mipsel-linux-gnu-objcopy", unit, fixed)
        symbols = dict(SYMBOLS)
        for symbol in run("mipsel-linux-gnu-nm", "-u", fixed).split():
            if symbol.startswith("func_"):
                symbols[symbol] = int(symbol[5:], 16)
        script.write_text("SECTIONS { . = 0x1b05138; .text : { *(.text) } /DISCARD/ : { *(*) }}\n"
                          + "\n".join(f"{key} = {value:#x};" for key, value in symbols.items()))
        run("mipsel-linux-gnu-ld", "-EL", "-T", script, fixed, "-o", elf)
        run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
        assert signature(blob.read_bytes()) == target
        print("16 direct call targets, 146 VU operations and 91 vector memory opcode/register pairs matched")
        run("cc", "-O2", "-Iinclude", "-Wno-int-to-pointer-cast", "-Wno-pointer-to-int-cast",
            HERE / "packets.c", "-o", tmp / "packets")
        print(run(tmp / "packets"), end="")


if __name__ == "__main__":
    main()
