"""Rebuild 5E50 and verify the caller, compact layout and weighted packet against retail."""
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
helpers = runpy.run_path(str(HERE.parent / "check_draw_faded_mesh/check.py"))
ROOT, run, words, vu = (helpers[name] for name in ("ROOT", "run", "words", "vu"))
CALLS = [0x2b3888, 0x2b73d8, 0x2b7320, 0x2d0af0, 0x2d0f58, 0x2b39c0]


def verify_weighted_color(code):
    # The three VMULx operations consume the distinct X lanes loaded into vf6..8.
    first = code.index(0x4be60858)
    assert code[first:first+3] == [0x4be60858, 0x4be71098, 0x4be818d8]
    end = next(i for i in range(first, len(code)) if code[i] >> 26 == 62)
    loads = [(w >> 16) & 31 for w in code[:first] if w >> 26 == 54]
    assert loads[-8:] == [6, 7, 8, 22, 23, 24, 9, 10]
    for weights in ((0, .125, 1), (.5, 1, 2)):
        original = [-4, 18, 200, 136]
        regs = {i: original.copy() for i in (1, 2, 3)}
        regs.update({6+i: [weight, 0, 0, 0] for i, weight in enumerate(weights)})
        regs.update({19: [0]*4, 20: [255]*4})
        for w in code[first:end]:
            if w >> 26 != 18:
                continue
            op, dest, left, right = w & 63, w >> 6 & 31, w >> 11 & 31, w >> 16 & 31
            if op == 24:
                regs[dest] = [v * regs[right][0] for v in regs[left]]
            elif op in (43, 47):
                regs[dest] = list(map(max if op == 43 else min, regs[left], regs[right]))
            else:
                assert op == 60 and dest == 5
                regs[right] = list(map(int, regs[left]))
        for i, weight in enumerate(weights):
            assert regs[1+i] == [int(min(255, max(0, v * weight))) for v in original]


def main():
    data = (ROOT / "build/overlay-audit/overlay-group11-file09335.bin").read_bytes()
    # The sole direct caller passes mesh, request, script and selection object.
    # A nonzero low half of the result updates both script fields.
    assert words(data[0x5cf0:0x5d18]) == [
        0x8e840000, 0x02a0282d, 0x0260302d, 0x0c6c1794, 0x03c0382d,
        0x3042ffff, 0x50400004, 0x96e20004, 0xa66200a8, 0xa67100aa,
    ]
    retail = words(data[0x5e50:0x6694])
    source = HERE.parent / "ovl_09335_draw_selected_mesh.c"
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        unit, fixed, script, elf, blob = [tmp / n for n in ("unit.o","fixed.o","unit.ld","unit.elf","unit.bin")]
        run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-O2", "-G0", "-g0", "-Iinclude", "-c", source, "-o", unit)
        run("mipsel-linux-gnu-objcopy", unit, fixed)
        names = [s for s in run("mipsel-linux-gnu-nm", "-u", fixed).split() if s != "U"]
        script.write_text("SECTIONS { . = 0x1b05e50; .text : { *(.text) } /DISCARD/ : { *(*) } }\n" +
                          "\n".join(f"{n} = 0x{n.split('_')[1]};" for n in names))
        run("mipsel-linux-gnu-ld", "-EL", "-T", script, fixed, "-o", elf)
        run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
        compiled = words(blob.read_bytes())
    assert vu(compiled) == vu(retail) and len(vu(retail)) == 111
    for code in (retail, compiled):
        limits = [w for w in code if w >> 26 == 49 and (w & 65535) in (0x44, 0x48)]
        assert len(limits) == 2 and {w & 65535 for w in limits} == {0x44, 0x48}
        assert len({w >> 21 & 31 for w in limits}) == 1
        assert sum(w >> 26 == 41 and w & 65535 == 1072 for w in code) == 3
        assert any(w >> 26 == 37 and w & 65535 == 1072 for w in code)
        helpers["packet"](code, CALLS)
        helpers["gif_channels"](code)
        helpers["check_projection_layout"](code, 4, False)
        helpers["verify_xyz"](code)
        verify_weighted_color(code)
    print("Four-argument caller, selection fields, 111 VU operations, weighted colors and both GIF launches verified")


if __name__ == "__main__":
    main()
