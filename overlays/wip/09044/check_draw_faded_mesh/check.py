"""Decode the retail face GIFtags and exercise the DMA-chain header calculation."""
from pathlib import Path
import struct

root = Path(__file__).resolve().parents[4]
data = (root / "build/overlay-audit/overlay-group11-file09044.bin").read_bytes()
regs = [0] * 32
tags = {}
for offset in range(0x3308, 0x334c, 4):
    ins, = struct.unpack_from("<I", data, offset)
    op, rs, rt, rd = ins >> 26, ins >> 21 & 31, ins >> 16 & 31, ins >> 11 & 31
    imm = ins & 0xffff
    if op == 9:
        regs[rt] = regs[rs] + imm
    elif op == 15:
        regs[rt] = imm << 16
    elif op == 13:
        regs[rt] = regs[rs] | imm
    elif op == 0 and ins & 63 in (56, 60):
        regs[rd] = (regs[rt] << ((ins >> 6 & 31) + (32 if ins & 63 == 60 else 0))) % (1 << 64)
    elif op == 63 and rs == 20:
        tags[imm] = regs[rt]
    else:
        raise AssertionError(hex(ins))

# lq from faceTag, then read the copied tag at bank+23. Multiply its high
# nibble by the accepted face count and add the one qword for the tag.
def word(offset):
    return struct.unpack_from("<I", data, offset)[0]

for offset, expected in {
    0x357c: 0x7a8201f0, 0x358c: 0x7de2fff0, 0x3890: 0x90860017,
    0x3894: 0x00063102, 0x3898: 0x00ce0019, 0x389c: 0xa08e0010,
    0x38ac: 0x00003012, 0x38b0: 0x20c60001, 0x38b4: 0xa4860000,
}.items():
    assert word(offset) == expected

for address in (0x1e0, 0x1f0):
    tag, registers = tags[address], tags[address + 8]
    nreg = tag >> 60
    assert (tag >> 58 & 3) == 0 and nreg == 9
    assert [(registers >> (4 * i)) & 15 for i in range(nreg)] == [2, 1, 4] * 3
    for faces in range(1, 9):
        tag_with_nloop = (tag & ~255) | faces
        assert tag_with_nloop & 0x7fff == faces
        qwc = 1 + nreg * faces
        assert qwc * 16 == 16 + faces * 144
print("Both retail PACKED GIFtags verified for all eight nonempty batch sizes")
