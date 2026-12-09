"""Run from the repository root in the ffx-decomp container.
Compare retail and independently linked WIP state updates. Most calls are deterministic
fixtures. The direct cases execute the original three-axis camera callee on each side.
"""

import re, sys, struct, subprocess, tempfile
from pathlib import Path
from fields import message_reads
from ee import execute, stream

sys.path.insert(0, "overlays/wip/check_ribbon_battle_scene")
from check_symbols import externals

B = 0x1B00000


def cmd(*args):
    return subprocess.check_output(args, text=True)


def check(d, cid, off):
    name = f"ovl_{cid:05}_{off:x}"
    src = Path("overlays/wip") / f"{cid:05}" / (name + ".c")
    cmd(
        "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc",
        "-O2",
        "-G0",
        "-g0",
        "-Ioverlays",
        "-Iinclude",
        "-c",
        src,
        "-o",
        d / "o",
    )
    cmd("mipsel-linux-gnu-objcopy", d / "o", d / "fixed.o")
    external = externals(d / "fixed.o")
    labels = {v: k for k, v in external.items() if not k.startswith("D_")}
    data = Path(f"build/overlay-audit/overlay-group11-file{cid:05}.bin").read_bytes()
    rom = stream(data[: len(data) // 4 * 4], B)
    (d / "ld").write_text(
        "SECTIONS {. = 0x100000; .text : {*(.text) *(.rodata*)} /DISCARD/ : {*(*)}}\n"
        + "\n".join(f"{k} = {v:#x};" for k, v in external.items())
    )
    cmd("mipsel-linux-gnu-ld", "-T", d / "ld", "-EL", d / "fixed.o", "-o", d / "x")
    cmd("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", d / "x", d / "b")
    ours = stream((d / "b").read_bytes(), 0x100000)
    tab = rom | ours
    addr, w = 0x500000, 0x510000
    states = [
        int(x) for x in re.findall(r"^    case (\d+):", src.read_text(), re.M)
    ] + [88, 0xFFFFFFFF]
    fields = {addr: message_reads(rom, addr) for addr in labels if addr >= B}
    print(
        cid,
        "packet slots",
        sum(len(v) for v in fields.values()),
        "callbacks",
        len(fields),
    )
    failures = {}
    assert len(set(states)) == 45
    for state in states:
        try:
            for n, fr in enumerate(
                [0, 4, 10, 20, 25, 30, 65, 70, 100, 0x80000000, 0x7FFFFFFF] * 3
            ):
                i = n % 11
                seed = n // 11
                cfg = dict(
                    ret=i % 2,
                    arg=addr,
                    event=[0x2350000, 0x2360000, 0x2370000, 0x2380000, 0x18B0046, 0][
                        i % 6
                    ],
                    fields=fields,
                    vectorMessages={B + 0x13AE0, B + 0x12AE8},
                )
                initial = {
                    addr: 0x502400,
                    addr + 4: w,
                    w + 0x18: state,
                    w + 0x34: 17,
                    w + 0x38: fr,
                    w + 0x3C: (0x7FFFFFFC, 0x80000002, 80)[i % 3],
                    w + 0x1C: 0x3ED00000,
                    0x550000: 0x030201,
                }
                initial.update(
                    {
                        p: (0x3F000000 + (p & 0xFFF))
                        if seed == 1
                        else (0x4AB00000 ^ (p >> 2))
                        if seed == 2
                        else 0
                        for p in range(0x7FFC00, 0x800000, 4)
                    }
                )
                a = execute(rom, B + off, labels, cfg, initial, rom)[1:]
                b = execute(ours, 0x100000, labels, cfg, initial, tab)[1:]
                assert a == b, (
                    [x for x in zip(a[0], b[0]) if x[0] != x[1]][:1],
                    a[1].items() - b[1].items(),
                    b[1].items() - a[1].items(),
                    len(a[0]),
                    len(b[0]),
                )
        except Exception as e:
            failures[state] = str(e)[:180]
    if cid == 9114:
        # State 150 reads back the character position, angles and scale after
        # supplying the initial position and a zero floating-point argument.
        arguments = {
            0x13AE0: "stack",
            0x13F08: 0,
            0x13E28: B + 0x4ED0,
            0x13F40: B + 0x5140,
            0x136B8: B + 0x1040,
        }
        expected = [(labels[B + fn], [B + 0x4AF0, value]) for fn, value in arguments.items()]
        callbacks = {name for name, _ in expected}
        character_fields = dict(fields)
        character_fields.update({B + fn: [(0, 4), (4, 4)] for fn in arguments})
        initial = {addr: 0x502400, addr + 4: w, w + 0x18: 150}
        for event in (0x02350000, 0x02360000, 0x02370000, 0x02380000, 0x018B0046, 0):
            cfg = dict(ret=0, arg=addr, event=event, fields=character_fields, vectorMessages=set())
            for code, entry, table in ((rom, B + off, rom), (ours, 0x100000, tab)):
                calls = execute(code, entry, labels, cfg, initial, table)[1]
                assert [call for call in calls if call[0] in callbacks] == expected, (cid, event)
        print(cid, "five character command payloads matched across six scenes")
    linear = B + (0x10FB8 if cid == 9114 else 0x107E0)
    directLabels = dict(labels)
    del directLabels[linear]
    direct = 0
    cases = [(200, 0), (411, 10), (900, 0), (700, 0)]
    if cid == 9114:
        cases.append((411, 65))
    executed = 0
    for state, fr in cases:
        for seed in range(3):
            cfg = dict(
                ret=1, arg=addr, event=0x2370000, fields=fields, vectorMessages=set()
            )
            initial = {
                addr: 0x502400,
                addr + 4: w,
                w + 0x18: state,
                w + 0x34: 17,
                w + 0x38: fr,
                w + 0x3C: 1,
                w + 0x1C: 0,
            }
            initial.update(
                {
                    p: [0, 0x3F000000 + (p & 0xFFF), 0x4AB00000 ^ (p >> 2)][seed]
                    for p in range(0x7FFC00, 0x800000, 4)
                }
            )
            a = execute(rom, B + off, directLabels, cfg, initial, rom)[1:]
            b = execute(tab, 0x100000, directLabels, cfg, initial, tab)[1:]
            assert a == b, (cid, state, seed)
            if cid == 9614 or state != 700:
                executed += 1
                assert B + 0x43B0 + 0xF8 in a[1] and B + 0x43B0 + 0xC8 in a[1]
            else:
                assert B + 0x43B0 + 0xF8 not in a[1]
            direct += 1
    assert executed == 12
    print(
        cid,
        executed,
        "direct linear-camera cases,",
        direct - executed,
        "absent-call cases",
    )
    assert not failures, (cid, failures)
    print(cid, len(states) * 33, "paired controller cases")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        for cid, off in [(9114, 0xB778), (9614, 0xB6F8)]:
            check(Path(temp), cid, off)
