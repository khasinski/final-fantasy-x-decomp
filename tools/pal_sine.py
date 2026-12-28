"""Generate the two resident PAL sine tables using only their angle definitions."""
import math
from pathlib import Path
import struct

GENERATED_SECTIONS = frozenset({".data.tk_sine", ".data.op_sine"})


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def quarter_sine():
    # Math_SinTable mirrors the first 8192 samples for the next quadrant.
    # Rounding to float first changes seven truncated values, including the last.
    for i in range(8192):
        yield int(32768 * f32(math.sin(i * math.pi / 16384)))


def effect_sine():
    # Round the input angle to binary64, then reduce it using pi truncated
    # to 64 fractional bits. Subtracting in integers preserves the tiny
    # residual at a half turn, which would vanish with binary64 pi alone.
    unit = 1 << 64
    pi = 0x3243F6A8885A308D3
    for i in range(4096):
        half_turns = (i + 1024) // 2048
        angle = int((i * math.pi / 2048) * unit)
        residual = (angle - half_turns * pi) / unit
        sample = math.sin(residual)
        yield f32(-sample if half_turns & 1 else sample)


def generate():
    folder = Path("build")
    folder.mkdir(exist_ok=True)
    for name, entries in (("quarter", map(str, quarter_sine())),
                          ("effect", (f"{v:.9e}f" for v in effect_sine()))):
        values = list(entries)
        lines = [", ".join(values[i:i+8]) + ",\n" for i in range(0, len(values), 8)]
        (folder / f"pal_sine_{name}.inc").write_text("".join(lines))


if __name__ == "__main__":
    generate()
