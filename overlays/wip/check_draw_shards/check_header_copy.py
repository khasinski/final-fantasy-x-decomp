"""Compare the five single-pass header gathers and stores in both EE objects with retail."""

from pathlib import Path
import tempfile

from check import ROOT, disassemble, run


SOURCE_OFFSETS = (0x100, 0x110, 0x120, 0x130, 0x160)
DEST_OFFSETS = (0, 0x10, 0x20, 0x30, 0x40)


def transfers(code):
    gather = []
    for op, args in code.values():
        if op == "pdivw":
            gather.clear()
        elif op == "pmflo":
            break
        elif op in ("lq", "sq"):
            offset, base = args[1].removesuffix(")").split("(")
            gather.append((op, args[0], base, int(offset, 0)))
    assert [(op, off) for op, _, _, off in gather] == (
        [("lq", off) for off in SOURCE_OFFSETS] + [("sq", off) for off in DEST_OFFSETS]
    )
    assert len({base for op, _, base, _ in gather if op == "lq"}) == 1
    assert len({base for op, _, base, _ in gather if op == "sq"}) == 1
    assert gather[0][2] != gather[-1][2]
    return gather


def check_overlaps(ops):
    # Align each destination qword with each sampled scratch qword in turn.
    for source in SOURCE_OFFSETS:
        for destination in DEST_OFFSETS:
            packet = source - destination
            original = {off: bytes(range(off // 16, off // 16 + 16)) for off in range(0, 0x200, 16)}
            expected = original.copy()
            for src, dst in zip(SOURCE_OFFSETS, DEST_OFFSETS):
                expected[packet + dst] = original[src]
            actual = original.copy()
            registers = {}
            for op, register, _, off in ops:
                if op == "lq":
                    registers[register] = actual[off]
                else:
                    actual[packet + off] = registers[register]
            assert actual == expected, (source, destination)


def main():
    with tempfile.TemporaryDirectory() as work:
        path = Path(work)
        for cid, start, size in ((9044, 0x1428, 1588), (9065, 0x1890, 1576)):
            source = ROOT / f"overlays/wip/{cid:05}/ovl_{cid:05}_draw_shards.c"
            run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-O2", "-G0", "-g0",
                "-Iinclude", "-Ioverlays", "-c", source, "-o", path / "unit.o")
            run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", path / "unit.o", path / "built.bin")
            raw = (ROOT / f"build/overlay-audit/overlay-group11-file{cid:05}.bin").read_bytes()
            (path / "retail.bin").write_bytes(raw[start:start + size])
            for name in ("built.bin", "retail.bin"):
                check_overlaps(transfers(disassemble(path / name, 0x1B00000 + start)))
            print(f"{cid}: retail and compiled header transfers passed all 25 source/destination overlaps")


if __name__ == "__main__":
    main()
