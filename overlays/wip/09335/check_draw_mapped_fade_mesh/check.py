"""Rebuild 73A8 and compare its compact triangle emitter with retail, offline."""
from pathlib import Path
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "09044/check_draw_generated_uv_mesh"))
from check import ROOT, run, words, vu, check_projection_layout

MASK64 = (1 << 64) - 1
MASK96 = (1 << 96) - 1


def verify_xyz(code, begin, packet_base):
    """Follow projection -> fixed-point conversion -> XYZ mask -> all three packet slots."""
    conversions = [0x4bcf797d, 0x4bd0817d, 0x4bd1897d]
    assert code[begin:begin + 3] == conversions
    end = [i for i in range(begin, len(code)) if code[i] >> 26 == 31 and code[i] >> 21 & 31 != 29][2]
    mask_regs = {w >> 16 & 31 for w in code[begin:end] if w >> 26 == 28 and w & 2047 == 0x489}
    assert len(mask_regs) == 1
    mask_reg = mask_regs.pop()
    make = next(i for i, w in enumerate(code[:begin]) if w >> 26 == 28 and
                w & 2047 == 0x389 and w >> 11 & 31 == mask_reg)
    regs = {0: 0}
    for w in code[make-9:make+1]:
        op, rs, rt, rd, shift = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31
        imm = w & 65535
        if op == 15:
            regs[rt] = (((imm ^ 32768) - 32768) << 16) & MASK64
        elif op == 9 and rs == 0:
            regs[rt] = ((imm ^ 32768) - 32768) & MASK64
        elif op == 0 and w & 63 in (60, 62) and rt in regs:
            regs[rd] = ((regs[rt] << (shift+32)) & MASK64 if w & 63 == 60 else regs[rt] >> (shift+32))
        elif op == 0 and w & 63 == 37 and rs in regs and rt in regs:
            regs[rd] = regs[rs] | regs[rt]
        elif op == 28 and w & 2047 == 0x389:
            regs[rd] = ((regs[rs] & MASK64) << 64) | (regs[rt] & MASK64)
    assert regs[mask_reg] == MASK96
    lanes = {i: (0x1234 << 96) | (i << 64) | (0xffaa << 32) | i for i in (15, 16, 17)}
    spills, writes = {}, {}
    for w in code[begin+3:end+1]:
        op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
        off = w & 65535
        if op == 18 and rs == 1:
            regs[rt] = lanes[rd]
        elif op == 28 and w & 2047 == 0x489:
            regs[rd] = regs[rs] & regs[rt]
        elif op == 31:
            (spills if rs == 29 else writes)[off] = regs[rt]
        elif op == 30 and rs == 29:
            regs[rt] = spills[off]
    xyz_base = code[end] >> 21 & 31
    bias = 0
    if xyz_base != packet_base:
        def origin(reg):
            add = next(w for w in reversed(code[:begin]) if w >> 26 == 9 and
                       w >> 16 & 31 == reg and w >> 21 & 31 != reg)
            return add >> 21 & 31, add & 65535
        xyz_origin, xyz_offset = origin(xyz_base)
        packet_origin, packet_offset = origin(packet_base)
        assert xyz_origin == packet_origin
        bias = xyz_offset - packet_offset
    assert writes == {(32 + k*48 - bias) & 65535: lanes[15+k] & MASK96 for k in range(3)}
    assert not any(w >> 26 == 43 and w & 65535 in (44, 92, 140) for w in code[begin:])


def main():
    source = HERE.parent / "ovl_09335_draw_mapped_fade_mesh.c"
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        unit, fixed, script, elf, blob = [tmp / n for n in ("unit.o","fixed.o","unit.ld","unit.elf","unit.bin")]
        run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc","-O2","-G0","-g0","-Iinclude","-c",source,"-o",unit)
        run("mipsel-linux-gnu-objcopy",unit,fixed)
        names = [s for s in run("mipsel-linux-gnu-nm","-u",fixed).split() if s != "U"]
        script.write_text("SECTIONS { . = 0x1b073a8; .text : { *(.text) } /DISCARD/ : { *(*) } }\n" +
                          "\n".join(f"{n} = 0x{n.split('_')[1]};" for n in names))
        run("mipsel-linux-gnu-ld","-EL","-T",script,fixed,"-o",elf)
        run("mipsel-linux-gnu-objcopy","-O","binary","-j",".text",elf,blob)
        compiled = words(blob.read_bytes())
    original = words((ROOT / "build/overlay-audit/overlay-group11-file09335.bin").read_bytes()[0x73a8:0x7d6c])
    assert vu(compiled) == vu(original)
    for code in (original, compiled):
        assert [(w & 0x3ffffff)*4 for w in code if w >> 26 == 3] == [
            0x2b3888, 0x2b73d8, 0x2b7320, 0x2d10d8, 0x2b39c0]
        tags = {w & 65535 for w in code if w >> 26 == 15}
        assert {0x902d, 0x9025} <= tags
        loads = [i for i,w in enumerate(code) if w >> 26 == 54 and (w >> 16 & 31) == 15]
        assert len(loads) == 2
        for arm, load in enumerate(loads):
            prior = loads[0]+1 if arm else 0
            check_projection_layout(code[prior:], 4, not arm)
            begin = code.index(0x4bcf797d, load)
            body = code[load:begin]
            assert any(w >> 26 == 37 and w & 65535 == 94 for w in body) == bool(arm)
            assert (0x4a49497d in body) == (not arm)  # vftoi4.z of the winding cross product
            assert (0x4a2a4b3c in body) == bool(arm)  # vmove.w of the assigned slot alpha
            stores = [w for w in body if w >> 26 == 62]
            assert [(w >> 16 & 31, w & 65535) for w in stores] == [
                (1,16), (2,64), (3,112), (4,0), (5,48), (6,96)]
            verify_xyz(code, begin, stores[0] >> 21 & 31)
    print("Both mapped branches agree on compact projection, color/ST stores, masked XYZ and calls.")


if __name__ == "__main__":
    main()
