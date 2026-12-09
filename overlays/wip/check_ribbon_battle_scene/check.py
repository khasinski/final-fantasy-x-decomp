"""Run from the repository root in the ffx-decomp toolchain container. Compare linked C and retail across every controller state."""

from pathlib import Path
import struct, subprocess, itertools, tempfile, sys, re
from binding import placement, BASE as base
from ee_trace import stream, execute

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "check_formation_scene"))
from fc import report
from check_symbols import externals


def cmd(*args):
    subprocess.run(args, check=True)


def bits(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def check(d, cid, entry):
    first = cid == 9196
    syms = placement(cid)
    source = Path("overlays/wip") / f"{cid:05}" / f"ovl_{cid:05}_ribbon_battle_scene.c"
    cmd(
        "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc",
        "-O2",
        "-G0",
        "-g0",
        "-c",
        source,
        "-o",
        d / "test.o",
    )
    cmd("mipsel-linux-gnu-objcopy", d / "test.o", d / "fixed.o")
    external = externals(d / "fixed.o")
    (d / "script.ld").write_text(
        "SECTIONS {. = 0x100000; .text : {*(.text) *(.rodata)} /DISCARD/ : {*(*)}}\n"
        + "\n".join(f"{k} = {v:#x};" for k, v in external.items())
    )
    cmd(
        "mipsel-linux-gnu-ld",
        "-T",
        d / "script.ld",
        "-EL",
        d / "fixed.o",
        "-o",
        d / "test.elf",
    )
    cmd(
        "mipsel-linux-gnu-objcopy",
        "-O",
        "binary",
        "-j",
        ".text",
        d / "test.elf",
        d / "test.bin",
    )
    start = int(
        next(
            x.split()[0]
            for x in subprocess.check_output(
                ["mipsel-linux-gnu-nm", d / "test.elf"], text=True
            ).splitlines()
            if x.endswith(f" func_{base + entry:08X}")
        ),
        16,
    )
    src = stream((d / "test.bin").read_bytes(), 0x100000)
    r = Path(f"build/overlay-audit/overlay-group11-file{cid:05}.bin").read_bytes()
    rom = stream(r[: len(r) // 4 * 4], base)
    size = 7644 if first else 7600
    report(d, cid, entry, r[entry : entry + size], external)
    addr, w = 0x500000, 0x510000
    both = rom | src
    n = 0
    for st, t, fr, busy in itertools.product(
        (
            0,
            20,
            30,
            31,
            32,
            40,
            50,
            51,
            52,
            53,
            54,
            55,
            56,
            90,
            91,
            100,
            101,
            57,
            58,
            70,
            71,
            80,
            10000,
            10001,
            1,
            29,
            59,
            102,
            0xFFFFFFFF,
        ),
        [
            bits(0),
            *(
                bits(v - 1 / 30) + i
                for v in (0.1, 0.17, 1.2, 1.3, 2.2, 4.45)
                for i in (-1, 0, 1)
            ),
            bits(5),
            0x7FC00000,
        ],
        (
            0,
            1,
            5,
            6,
            28,
            29,
            43,
            44,
            58,
            59,
            118,
            119,
            124,
            125,
            176,
            177,
            0x7FFFFFFF,
            0xFFFFFFFF,
        ),
        (0, 2),
    ):
        initial = {
            addr: 0x7358,
            0x550000: 0x19510304,
            syms["otherCharacter"]: 3,
            w + 0xC38: 4 if busy else 0,
            w + 0x84: 0xFFFFFFFF if fr % 3 else 32,
            syms["cameraOffset"] + 12: 0x3E800000,
            w + 0x2A24: (fr % 9),
            syms["soundOwner"]: 0x8111,
            syms["actors"]: 34,
            syms["actors"] + 4: 75,
            **{syms["sourcePosition"] + 4 * i: bits(i + 0.5) for i in range(3)},
            syms["emitterResource"]: 0x99004,
            syms["position"] + 4: bits(13.5),
            addr + 4: w,
            w + 0x2A18: st,
            w + 0x2A1C: t,
            w + 0x2A20: t,
            w + 0x2A28: fr,
            w + 0x24: 1,
            w + 0x28: 2,
            syms["phase"]: 17,
            syms["model"]: 43,
            syms["indexValue"]: 72,
            syms["character"]: 81,
            syms["effect"] + 44: 0x113,
            syms["position"] + 12: 314,
        }
        cfg = dict(
            arg=addr,
            polls=busy,
            waitMotion=busy,
            battleMode=fr & 1,
            getResource=0x123450,
        )
        a = execute(rom, base + entry, syms, cfg, initial, rom)[1:]
        b = execute(src, start, syms, cfg, initial, both)[1:]
        assert a == b, (
            cid,
            st,
            t,
            fr,
            busy,
            list(zip(a[0], b[0]))
            if len(a[0]) != len(b[0])
            else [(x, y) for x, y in zip(a[0], b[0]) if x != y],
            a[1].items() - b[1].items(),
            b[1].items() - a[1].items(),
        )
        assert [x[0] for x in a[0]].count("sample") == int(first)
        if st == 32 and fr == 118:
            ids = [args[0] for name, args in a[0] if name == "visible"]
            assert ids == ([4, 3, 81, 25] if first else [4, 25])
        if st == 20 and fr in (43, 44):
            signal = fr == (43 if first else 44)
            assert a[1][syms["phase"]] == (10 if signal else 17)
        if st == 0:
            assert a[1][w + 0x2A18] == 101
            assert [name for name, _ in a[0]][:5] == [
                "battleMode",
                "getResource",
                "setResource",
                "initEffect",
                "modeEffect",
            ]
        n += 1
    print(cid, n, "paired controller traces")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        for cid, entry in [(9196, 0x7A38), (9577, 0x7338)]:
            check(Path(temp), cid, entry)
