"""Run from the repository root in the ffx-decomp toolchain container.
Compare linked C with retail instructions, global writes and typed callback arguments.
Callees use deterministic fixtures. Local pointers are compared by their referenced data.
The retail overlay blobs are read from build/overlay-audit.
"""

import itertools, re, struct, subprocess, tempfile
from pathlib import Path
from placements import BASE, placement, callback, signed
from ee_trace import execute, stream
from fc import report


def cmd(*args):
    return subprocess.check_output(args).decode()


def external_symbols(obj):
    resident = {
        k: int(v, 16)
        for k, v in re.findall(
            r"^(\w+) = (0x\w+);", Path("config/symbol_addrs.txt").read_text(), re.M
        )
    }
    resident.update(
        dpadd=0x2EBBB0,
        dpsub=0x2EBC08,
        dpmul=0x2EBC70,
        dptoli=0x2EC2A0,
        dptofp=0x2EC440,
        fptodp=0x2ED038,
    )
    result = {}
    for line in cmd("mipsel-linux-gnu-nm", "-u", obj).splitlines():
        name = line.split()[-1]
        m = re.fullmatch(r"(?:D|func)_([A-Fa-f0-9]{8})", name)
        result[name] = int(m[1], 16) if m else resident[name]
    return result


def main(d):
    for cid, entry, jt in [
        (9559, 0x72A8, 0xB760),
        (9655, 0x72A8, 0xB640),
        (9711, 0x6DD0, 0xB080),
        (9712, 0x6DD0, 0xAF50),
    ]:
        src = Path("overlays/wip") / f"{cid:05}" / f"ovl_{cid:05}_formation_scene.c"
        cmd(
            "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc",
            "-Btools/cc/ee-as-delay-r5900/",
            "-O2",
            "-G0",
            "-g0",
            "-Iinclude",
            "-c",
            src,
            "-o",
            d / "probe.o",
        )
        cmd("mipsel-linux-gnu-objcopy", d / "probe.o", d / "fixed.o")
        s = placement(cid)
        data = Path(
            "build/overlay-audit/overlay-group11-file%05d.bin" % cid
        ).read_bytes()
        rom = stream(data[: len(data) // 4 * 4], BASE)
        target = stream(data[entry : entry + 0x4000], BASE + entry)
        entries = struct.unpack_from("<101I", data, jt)
        table = rom
        assert len(set(entries)) == 13 and [
            i for i, x in enumerate(entries) if x != entries[2]
        ] == [0, 1, 3, 6, 8, 9, 13, 16, 21, 23, 24, 100]
        external = external_symbols(d / "fixed.o")
        (d / "script.ld").write_text(
            "SECTIONS {. = 0x100000; .text : {*(.text) *(.rodata)} /DISCARD/ : {*(*)}}\n"
            + "\n".join(f"{k}={v:#x};".replace("=", " = ") for k, v in external.items())
        )
        cmd(
            "mipsel-linux-gnu-ld",
            "-T",
            d / "script.ld",
            "-EL",
            d / "fixed.o",
            "-o",
            d / "probe.elf",
        )
        cmd(
            "mipsel-linux-gnu-objcopy",
            "-O",
            "binary",
            "-j",
            ".text",
            d / "probe.elf",
            d / "probe.bin",
        )
        ours = stream((d / "probe.bin").read_bytes(), 0x100000)
        start = int(
            next(
                line.split()[0]
                for line in cmd("mipsel-linux-gnu-nm", d / "probe.elf").splitlines()
                if line.endswith(f" func_{BASE + entry:08X}")
            ),
            16,
        )
        tail = entries[100] - BASE
        while struct.unpack_from("<I", data, tail)[0] != 0x03E00008:
            tail += 4
        report(d, cid, entry, data[entry : tail + 8], external)
        both = rom | ours
        n = 0
        for st in list(range(101)) + [101, 0xFFFFFFFF]:
            for variant in range(24):
                m = {
                    s[k]: v
                    for k, v in dict(
                        character=23,
                        readySent=variant >> 1 & 1,
                        motionReady=variant >> 2 & 1,
                        particlesReady=variant >> 1 & 1,
                        resourceReady=variant & 1,
                        state=st,
                        secondaryEnabled=variant & 1,
                        actorCount=(variant % 5) - 1,
                        soundHandle=99,
                        stateFrame=65535,
                    ).items()
                }
                m = {k: v & 0xFFFFFFFF for k, v in m.items()}
                m[s["timeLine"] + 4] = 0x2D000 + (variant % 3) - 1
                m[s["timeLine"] + 8] = 0
                if variant >= 12:
                    m[s["timeLine"] + 4] = (0x80000000 + variant % 3) & 0xFFFFFFFF
                    m[s["timeLine"] + 8] = 0x7FFFFFFF
                cfg = dict(
                    zip(
                        callback,
                        [
                            0 if variant else -1,
                            0,
                            (-1, 0, 1, 2)[variant % 4],
                            variant & 1,
                            variant in (4, 16),
                        ],
                    )
                )
                a = execute(target, BASE + entry, s, cfg, m, table)
                b = execute(ours, start, s, cfg, m, both)
                assert a == b, (cid, st, variant, a, b)
                n += 1
        stormCases = [
            (f, 1, 1)
            for f in (
                0,
                19,
                20,
                21,
                32,
                34,
                35,
                89,
                90,
                119,
                120,
                150,
                179,
                183,
                184,
                189,
                190,
                191,
                194,
                220,
                221,
                249,
                250,
                274,
                303,
                32767,
                65535,
            )
        ] + [(0, 1, 0), (0, 0, 0), (150, 0, 1)]
        for frame, run, latch in stormCases:
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=16,
                    stormStarted=latch,
                    stormFrame=frame,
                ).items()
            }
            for i in range(3):
                base = s["party"] + 0xD0 * i
                for j in range(4):
                    m[base + 0x40 + 4 * j] = 0x41000000 + (j + i) * 0x10000
                    m[s["stormDirs"] + 16 * i + j * 4] = 0x3E000000 + j * 0x10000
            for i in (0, 1, 2, 3, 4, 511):
                base = s["beams"] + 0x40 * i
                for k, v in [
                    (0x20, int(i > 2 or (frame + i) % 3 != 0)),
                    (0x28, (frame + i) % 9),
                    (0x2C, 4 + i),
                ]:
                    m[base + k] = v
            for j in range(12):
                m[0x410000 + 0x90 + 4 * j] = 0x41000000 + j * 0x10000
            cfg = {
                "Sg_GetCurExecFrames": run,
                "varyRandom": True,
                "random_bits": 0x3FA80000,
                "directionAngle": 0x321,
                "getLayer": 0x410000,
                "allocateSprite": 0x550000,
            }
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            if a != b:
                import itertools as it

                print(
                    "storm difference",
                    cid,
                    frame,
                    run,
                    latch,
                    next(
                        (
                            (i, x, y)
                            for i, (x, y) in enumerate(it.zip_longest(a[1], b[1]))
                            if x != y
                        ),
                        None,
                    ),
                    [
                        (hex(k), a[2].get(k), b[2].get(k))
                        for k in set(a[2]) | set(b[2])
                        if a[2].get(k) != b[2].get(k)
                    ][:12],
                    flush=True,
                )
                raise AssertionError
            assert a[2][s["state"]] == (
                21 if run and signed(frame + 1, 16) >= 304 else 16
            )
        print(cid, len(stormCases), "paired storm paths passed")
        for frame, run, latch, mode, avail in itertools.product(
            (0, 30, 59, 60, 89), (0, 1), (0, 1), range(6), (0, 1, 16)
        ):
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=23,
                    sparksStarted=latch,
                    sparksFrame=frame,
                    actorCount=3,
                    enablePartA=mode == 1,
                    enablePartB=mode == 2,
                    enableAuxA=mode == 3,
                    enableAuxB=mode == 4,
                    alternateScript=mode == 5,
                ).items()
            }
            for i in range(3):
                base = s["targets"] + 0xD0 * i
                for off, value in [
                    (0, 13 + i),
                    (4, 127 - i),
                    (0x14, 0xFF00),
                    (0x30, 0x41000000 + i * 0x800000),
                    (0x38, 0xC1000000 + i * 0x800000),
                ]:
                    m[base + off] = value
            cfg = {
                "Sg_GetCurExecFrames": run,
                "height_bits": 0x41700000,
                "random_bits": 0x3FA80000,
                "available": avail,
            }
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            assert a == b, (cid, frame, run, latch, mode, avail, a, b)
            assert a[2][s["state"]] == (24 if run and frame == 89 else 23)
        print(cid, 360, "paired spark paths passed")
        for frame, run, latch, group, anim in itertools.product(
            (0, 89, 109, 204, 214, 259, 260, 277, 319, 65535),
            (0, 1),
            (0, 1),
            ((195, 193, 193), (196, 194, 194), (192, 192, 192)),
            (19, 23, 28),
        ):
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=3,
                    gatherStarted=latch,
                    gatherFrame=frame,
                    actorCount=3,
                ).items()
            }
            for i in range(3):
                base = s["party"] + 0xD0 * i
                for off, value in [
                    (8, group[i]),
                    (12, 28),
                    (16, anim),
                    (0x16, 0xFC00),
                    (0x1C, 0x40A00000),
                    (0x20, 0x42000000),
                ]:
                    m[base + off] = value
                m[s["targets"] + i * 0xD0 + 0x24] = 0x41A00000
            cfg = {"Sg_GetCurExecFrames": run, "ratio_bits": 0x3D000000}
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            assert a == b, (cid, frame, run, latch, group, anim, a, b)
            assert a[2][s["state"]] == (
                6 if run and signed(frame + 1, 16) >= 320 else 3
            )
        print(cid, 360, "paired gather paths passed")
        for frame, run, latch, ages, motions, anim in itertools.product(
            (0, 85, 105, 125, 165, 225, 264, 65535),
            (0, 1),
            (0, 1),
            ((50, 20, 20), (63, 30, 27)),
            ((196, 194, 194), (197, 195, 195), (194, 196, 197)),
            (1, 9),
        ):
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=8,
                    ascentStarted=latch,
                    ascentFrame=frame,
                ).items()
            }
            for i in range(3):
                base = s["party"] + 0xD0 * i
                for off, value in [
                    (8, motions[i]),
                    (12, 9),
                    (16, anim),
                    (0x1A, ages[i]),
                ]:
                    m[base + off] = value
            cfg = {"Sg_GetCurExecFrames": run}
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            assert a == b, (cid, frame, run, latch, ages, motions, anim, a, b)
            assert a[2][s["state"]] == (
                9 if run and signed(frame + 1, 16) >= 265 else 8
            )
        print(cid, 384, "paired ascent paths passed")
        for frame, run, latch, motion, anim, armed, step in itertools.product(
            (0, 131, 151, 189),
            (0, 1),
            (0, 1),
            (197, 198, 199),
            (20, 23, 30),
            (0, 1),
            (30, 51),
        ):
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=9,
                    flightStarted=latch,
                    flightFrame=frame,
                    flightArmed=armed,
                    flightStep=step,
                    flightElapsed=65535,
                ).items()
            }
            base = s["party"] + 0xD0
            for off, value in [(4, 9), (8, motion), (12, 30), (16, anim)]:
                m[base + off] = value
            m[s["ascentFlash"] + 0x1E] = 1
            for i in range(12):
                m[s["flightPoints"] + 4 * i] = 0x42000000 + i * 0x10000
            for i in range(3):
                m[s["spriteStyle"] + 4 * i] = 11 + i
                m[s["spriteColor"] + 4 * i] = 21 + i
                for j in range(3):
                    m[s["flightPaths"] + 0x30 * i + 4 * j] = 0x41000000 + j * 0x10000
            cfg = {"Sg_GetCurExecFrames": run}
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            assert a == b, (cid, frame, run, latch, motion, anim, armed, step, a, b)
            assert a[2][s["state"]] == (13 if run and frame == 189 else 9)
        print(cid, 576, "paired flight paths passed")
        delay = 30 if cid in (9655, 9712) else 0
        burstFrames = sorted(
            set(
                [0, 5, 149, 150, 32767, 65535]
                + [delay + i for i in [0, 14, 15, 29, 30, 54, 55, 61, 203, 204]]
            )
        )
        for frame, run, latch, lang, cooldown in itertools.product(
            burstFrames, (0, 1), (0, 1), (0, 1), (0, 2)
        ):
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=21,
                    burstStarted=latch,
                    burstFrame=frame,
                    burstShots=4,
                    burstDelay=cooldown,
                    actorCount=3,
                    character=51,
                ).items()
            }
            for i in range(3):
                m[s["targets"] + 0xD0 * i] = 95 + i
                m[s["targets"] + 0xD0 * i + 0x24] = 0x42000000 + i * 0x800000
            cfg = {"Sg_GetCurExecFrames": run, "getLayer": 43, "FFXGetLang": lang}
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            assert a == b, (cid, frame, run, latch, lang, cooldown, a, b)
            assert a[2][s["state"]] == (
                23 if run and signed(frame + 1, 16) >= delay + 205 else 21
            )
        print(cid, len(burstFrames) * 16, "paired burst paths passed")
        for frame, run, latch, actorFrames, fade in itertools.product(
            (0, 39, 40, 41, 158, 159, 32767, 65535),
            (0, 1),
            (0, 1),
            ((17, 20, 84), (20, 20, 20), (16, 19, 83)),
            (0, 14, 15, 65535),
        ):
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=24,
                    finaleStarted=latch,
                    finaleFrame=frame,
                    fadeFrame=fade,
                ).items()
            }
            for i in range(3):
                base = s["party"] + 0xD0 * i
                for off, value in [
                    (4, 9 + i),
                    (8, 200),
                    (12, 20),
                    (16, actorFrames[i]),
                    (0x16, 0xFF00),
                ]:
                    m[base + off] = value
                for j in range(4):
                    m[base + 0x40 + 4 * j] = 0x42000000 + j * 0x800000
            for j in range(4):
                m[s["originalCenter"] + 4 * j] = 0x40000000 + j * 0x800000
            cfg = {"Sg_GetCurExecFrames": run, "getLayer": 43}
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            assert a == b, (cid, frame, run, latch, actorFrames, fade, a, b)
            assert a[2][s["state"]] == (
                100 if run and signed(frame + 1, 16) >= 160 else 24
            )
        print(cid, 384, "paired finale paths passed")
        if cid in (9655, 9712):
            for frame, run, latch, mask in itertools.product(
                (0, 18, 19, 20, 32767, 65535), (0, 1), (0, 1), range(4)
            ):
                m = {
                    s[k]: v
                    for k, v in dict(
                        resourceReady=1,
                        readySent=1,
                        motionReady=1,
                        particlesReady=1,
                        state=0,
                        openingStarted=latch,
                        openingFrame=frame,
                        enablePartA=mask & 1,
                        enablePartB=mask >> 1,
                        actorCount=3,
                        auxCount=2,
                    ).items()
                }
                m[s["targets"] + 4] = 0x1234
                cfg = {"Sg_GetCurExecFrames": run}
                a = execute(target, BASE + entry, s, cfg, m, table)
                b = execute(ours, start, s, cfg, m, both)
                assert a == b, (cid, frame, run, latch, mask, a, b)
                assert a[2][s["state"]] == (
                    21 if run and signed(frame + 1, 16) >= 20 else 0
                )
            print(cid, 96, "paired short-opening paths passed")
        if cid in (9559, 9711):
            for frame, run, latch, mask in itertools.product(
                (0, 1, 5, 6, 12, 21, 22, 25, 62, 65535), (0, 1), (0, 1), range(4)
            ):
                m = {
                    s[k]: v
                    for k, v in dict(
                        resourceReady=1,
                        readySent=1,
                        motionReady=1,
                        particlesReady=1,
                        state=0,
                        openingStarted=latch,
                        openingFrame=65535,
                        openingRemaining=frame,
                        enablePartA=mask & 1,
                        enablePartB=mask >> 1,
                        openingMode=2 if mask & 1 else 0,
                        openingBusy=mask >> 1,
                        actorCount=3,
                        auxCount=2,
                    ).items()
                }
                m[s["party"] + 0x16] = 0xFE00
                for j in range(4):
                    m[s["formationCenter"] + j * 4] = 0x41000000 + j * 0x800000
                cfg = {
                    "Sg_GetCurExecFrames": run,
                    "height_bits": 0x41F00000,
                    "getLayer": 43,
                    "setMotion": frame,
                }
                a = execute(target, BASE + entry, s, cfg, m, table)
                b = execute(ours, start, s, cfg, m, both)
                assert a == b, (cid, frame, run, latch, mask, a, b)
                assert a[2][s["state"]] == (1 if run and frame == 1 else 0)
            print(cid, 160, "paired full-opening paths passed")
        for frame, run, latch in itertools.product(
            (0, 1, 44, 45, 46, 103, 104, 105, 32767, 65535), (0, 1), (0, 1)
        ):
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=6,
                    descentStarted=latch,
                    descentFrame=frame,
                ).items()
            }
            for i in range(3):
                m[s["party"] + 0xD0 * i + 0x44] = 0x42000000 + i * 0x800000
            cfg = {"Sg_GetCurExecFrames": run}
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            assert a == b, (cid, frame, run, latch, a, b)
            assert a[2][s["state"]] == (
                8 if run and signed(frame + 1, 16) >= 105 else 6
            )
        print(cid, 40, "paired descent paths passed")
        count = 0
        for frame, run, latch in itertools.product(
            (0, 58, 59, 60, 32766, 32767, 65534, 65535), (0, 1), (0, 1)
        ):
            m = {
                s[k]: v
                for k, v in dict(
                    resourceReady=1,
                    readySent=1,
                    motionReady=1,
                    particlesReady=1,
                    state=13,
                    formationStarted=latch,
                    formationFrame=frame,
                ).items()
            }
            for i in range(3):
                m[s["spriteColor"] + 4 * i] = 13 + i
                m[s["spriteStyle"] + 4 * i] = 23 + i
                for j in range(4):
                    m[s["party"] + 0xD0 * i + 0x40 + 4 * j] = 0x123400 + i * 4 + j
            cfg = {"Sg_GetCurExecFrames": run}
            a = execute(target, BASE + entry, s, cfg, m, table)
            b = execute(ours, start, s, cfg, m, both)
            assert a == b, (cid, frame, run, a, b)
            assert a[0] == 0 and a[2][s["state"]] == (
                16 if run and signed(frame + 1, 16) >= 60 else 13
            )
            assert sum(c[0] == "startSprite" for c in a[1]) == (0 if latch else 3)
            if not latch:
                for i, j in itertools.product(range(3), range(4)):
                    want = m[s["party"] + 0xD0 * i + 0x40 + 4 * j]
                    assert (
                        a[2][s["trails"] + 0x80 * i + 4 * j]
                        == a[2][s["markers"] + 0x50 * i + 0x30 + 4 * j]
                        == want
                    )
            count += 1
        print(cid, count, "paired formation frame paths passed")
        print(cid, n, "paired complete dispatch and frame paths passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as tmp:
        main(Path(tmp))
