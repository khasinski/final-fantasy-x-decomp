"""Bounded EE execution for the instruction subset used by the four retail and compiled controllers."""

import struct
from placements import signed, callback, arity


def stream(raw, base):
    return {base + 4 * i: x[0] for i, x in enumerate(struct.iter_unpack("<I", raw))}


def execute(code, entry, syms, cfg, initial, table):
    fcc = [False]
    allocation = [0]
    draw = [0]
    vu = [0] * 32
    hilo = [0, 0]
    hilo1 = [0, 0]
    fp = [0] * 32
    r = [0] * 32
    r[29] = 0x800000
    m = initial.copy()
    calls = []
    pc = entry
    fu = {syms[k]: (k, n) for k, n in zip(callback, arity)}

    def step(p):
        x = code[p]
        op = x >> 26
        s = x >> 21 & 31
        t = x >> 16 & 31
        rd = x >> 11 & 31
        imm = signed(x, 16)
        a = r[s]
        b = r[t]
        dest = (a + imm) & 0xFFFFFFFF
        if op in (3, 2):
            to = (x & 0x3FFFFFF) * 4
            step(p + 4)
            if to in fu:
                name, n = fu[to]
                args = r[4 : 4 + n]
                if name in ("dpadd", "dpsub", "dpmul", "dptofp", "fptodp", "dptoli"):
                    unpack = lambda x, a, b: struct.unpack(
                        "<" + a, struct.pack("<" + b, x)
                    )[0]
                    if name == "dptoli":
                        r[2] = int(unpack(r[4], "d", "Q")) & 0xFFFFFFFF
                    elif name == "fptodp":
                        r[2] = unpack(unpack(fp[12], "f", "I"), "Q", "d")
                    elif name == "dptofp":
                        fp[0] = unpack(unpack(r[4], "d", "Q"), "I", "f")
                    else:
                        v, w = (unpack(r[k], "d", "Q") for k in (4, 5))
                        r[2] = unpack(
                            v + w
                            if name == "dpadd"
                            else v - w
                            if name == "dpsub"
                            else v * w,
                            "Q",
                            "d",
                        )
                    return p + 8
                if name == "sampleSpline":
                    args += fp[12:13]

                def local(addr):
                    return 0x7F0000 <= addr <= 0x800000

                def values(addr, count=4):
                    return tuple(
                        m.get(addr + 4 * j, table.get(addr + 4 * j, 0))
                        for j in range(count)
                    )

                def ptr(addr):
                    return "local" if local(addr) else addr

                floatbits = lambda f: struct.unpack("<I", struct.pack("<f", f))[0]
                asfloat = lambda b: struct.unpack("<f", struct.pack("<I", b))[0]
                if name == "directionAngle":
                    args = fp[12:14]
                if name == "directionMatrix":
                    args = [args[0], values(args[1])]
                if name in ("normalize", "scaled", "addVec", "subtractVec"):
                    v = values(r[5])
                    args = [ptr(r[4]), ptr(r[5]), v]
                    if name in ("addVec", "subtractVec"):
                        w = values(r[6])
                        args.extend([ptr(r[6]), w])
                        out = [
                            asfloat(x) + (1 if name == "addVec" else -1) * asfloat(y)
                            for x, y in zip(v, w)
                        ]
                    elif name == "scaled":
                        args.append(fp[12])
                        out = [asfloat(x) * asfloat(fp[12]) for x in v]
                    else:
                        out = [asfloat(x) * 0.125 for x in v]
                    for j, val in enumerate(out):
                        m[r[4] + 4 * j] = floatbits(val)
                if name == "beam":
                    args = [
                        ptr(r[4]),
                        values(r[4]),
                        ptr(r[5]),
                        values(r[5]),
                        *r[6:10],
                        fp[12],
                    ]
                if name == "copyCenter":
                    for i in range(0, 16, 4):
                        m[args[0] + i] = m.get(args[1] + i, 0)
                if name == "turnMatrix":
                    m[args[0]] = 0x3F800000
                    args[0] = "local matrix"
                if name == "transformOffset":
                    assert args[0] == args[2]
                    if local(args[1]):
                        assert m[args[1]] == 0x3F800000
                    args = [ptr(args[1]), values(args[2])]
                    if local(r[5]):
                        for i in range(4):
                            m[r[4] + 4 * i] = 0x41000000 + 0x800000 * i
                    else:
                        offset = asfloat(args[1][2]) * 0.125
                        for i in range(3):
                            m[r[4] + 4 * i] = floatbits(asfloat(args[1][i]) + offset)
                if name == "allocateSpark":
                    result = (
                        0x500000 + allocation[0] * 0x60
                        if allocation[0] < cfg.get("available", 0)
                        else 0
                    )
                    allocation[0] += 1
                    calls.append((name,))
                    r[2] = result
                    return p + 8
                if name == "actorScale":
                    for i in range(4):
                        m[args[1] + 4 * i] = 0x41000000 + i * 0x800000
                    args[1] = "scale output"
                if name == "modelHeight":
                    fp[0] = 0x42000000
                if name == "frameRatio":
                    fp[0] = cfg.get("ratio_bits", 0x3E800000)
                if name == "effectOffset":
                    for i in range(4):
                        m[args[0] + 4 * i] = 0x41000000 + i * 0x800000
                    args[0] = "offset"
                    args.append(fp[12])
                if name == "readJoint" and 0x7FF000 <= args[3] <= 0x800000:
                    for i in range(4):
                        m[args[3] + 4 * i] = (
                            0x41000000 + args[1] * 0x10000 + i * 0x800000
                        )
                    args[3] = "joint output"
                if name == "randomValue":
                    fp[0] = cfg.get("random_bits", 0x3F400000)
                    if cfg.get("varyRandom"):
                        fp[0] = 0x3F800000 + ((draw[0] * 1931741 + 363323) & 0x7FFFFF)
                        draw[0] += 1
                if name == "characterHeight":
                    fp[0] = cfg.get("height_bits", 0)
                if name == "setLayerScale":
                    args += fp[12:14]
                if name == "placeActor":
                    args += fp[12:15]
                if name in ("circleParty", "moveAlongPath", "targetCircle"):
                    args += fp[12:13]
                if name == "startSprite" and local(r[5]):
                    args[1] = values(r[5], 12)
                if name == "startSprite":
                    args += [m.get(r[29] + i, 0) for i in (0, 8)] + fp[12:15]
                if name == "startEffect":
                    args += fp[12:20] + [m.get(r[29], 0)]
                calls.append((name, *args))
                r[2] = cfg.get(name, 0) & 0xFFFFFFFF
                return p + 8 if op == 3 else r[31]
            if op == 3:
                r[31] = p + 8
            return to
        if op == 0 and x & 63 == 8:
            step(p + 4)
            return a
        if op in (1, 4, 5, 6, 7, 20, 21, 22, 23):
            take = (
                {
                    1: signed(a) >= 0 if t == 1 else signed(a) < 0,
                    4: a == b,
                    5: a != b,
                    6: signed(a) <= 0,
                    7: signed(a) > 0,
                    20: a == b,
                    21: a != b,
                    22: signed(a) <= 0,
                    23: signed(a) > 0,
                }
            )[op]
            if take or op < 20:
                step(p + 4)
            return p + 4 + 4 * imm if take else p + 8
        if op in (9, 25):
            r[t] = dest
        elif op == 15:
            r[t] = (x & 65535) << 16
        elif op == 14:
            r[t] = a ^ (x & 65535)
        elif op == 12:
            r[t] = a & (x & 65535)
        elif op == 13:
            r[t] = a | (x & 65535)
        elif op in (10, 11):
            r[t] = int((signed(a) if op == 10 else a) < imm)
        elif op == 28 and x & 63 == 26:
            if b:
                q = int(signed(a) / signed(b))
                hilo1[:] = [(signed(a) - q * signed(b)) & 0xFFFFFFFF, q & 0xFFFFFFFF]
        elif op == 28 and x & 63 in (16, 18):
            r[rd] = hilo1[((x & 63) - 16) // 2]
        elif op == 28 and x & 63 == 0:
            v = ((hilo[0] << 32) | hilo[1]) + signed(a) * signed(b)
            hilo[:] = [(v >> 32) & 0xFFFFFFFF, v & 0xFFFFFFFF]
            r[rd] = hilo[1]
        elif op == 18:
            if s == 5:
                vu[rd] = b & 0xFFFFFFFF
            elif s == 1:
                r[t] = vu[rd]
            elif x == 0x4A0203BD:
                vu[2] = struct.unpack(
                    "<I",
                    struct.pack(
                        "<f",
                        abs(struct.unpack("<f", struct.pack("<I", vu[2]))[0]) ** 0.5,
                    ),
                )[0]
            elif x not in (0x4A0003BF, 0x4B0000A0):
                raise ValueError(hex(p), hex(x))
        elif op == 17:
            if s == 8:
                take = fcc[0] == bool(t & 1)
                if take or not t & 2:
                    step(p + 4)
                return p + 4 + 4 * imm if take else p + 8
            elif s == 16 and (x & 63) in (50, 52, 54):
                v, w = (
                    struct.unpack("<f", struct.pack("<I", fp[k]))[0] for k in (rd, t)
                )
                fcc[0] = {50: v == w, 52: v < w, 54: v <= w}[x & 63]
            elif s == 4:
                fp[rd] = b & 0xFFFFFFFF
            elif s == 0:
                r[t] = fp[rd]
            elif s == 16 and (x & 63) == 36:
                fp[x >> 6 & 31] = (
                    int(struct.unpack("<f", struct.pack("<I", fp[rd]))[0]) & 0xFFFFFFFF
                )
            elif s == 20 and (x & 63) == 32:
                fp[x >> 6 & 31] = struct.unpack(
                    "<I", struct.pack("<f", signed(fp[rd]))
                )[0]
            elif s == 16 and (x & 63) in (0, 1, 2, 3):
                fl = lambda bits: struct.unpack("<f", struct.pack("<I", bits))[0]
                val = (
                    fl(fp[rd]) * fl(fp[t])
                    if (x & 63) == 2
                    else fl(fp[rd]) / fl(fp[t])
                    if (x & 63) == 3
                    else fl(fp[rd]) + (1 if (x & 63) == 0 else -1) * fl(fp[t])
                )
                fp[x >> 6 & 31] = struct.unpack("<I", struct.pack("<f", val))[0]
            elif s == 16 and (x & 63) == 7:
                fp[x >> 6 & 31] = fp[rd] ^ 0x80000000
            elif s == 16 and (x & 63) == 6:
                fp[x >> 6 & 31] = fp[rd]
            else:
                raise ValueError(hex(p), hex(x))
        elif op == 49:
            if syms["angleTable"] <= dest < syms["angleTable"] + 0x4000:
                fp[t] = 0x3E000000 + ((dest - syms["angleTable"]) * 97)
            else:
                fp[t] = m.get(dest, table.get(dest, 0))
        elif op == 57:
            m[dest] = fp[t]
        elif op == 55:
            r[t] = sum(
                m.get(dest + j, table.get(dest + j, 0)) << (8 * j) for j in (0, 4)
            )
        elif op == 63:
            for j in (0, 4):
                m[dest + j] = b >> (8 * j) & 0xFFFFFFFF
        elif op == 30:
            r[t] = sum(m.get(dest + j, 0) << (8 * j) for j in (0, 4, 8, 12))
        elif op == 31:
            for j in (0, 4, 8, 12):
                m[dest + j] = b >> (8 * j) & 0xFFFFFFFF
        elif op == 33:
            r[t] = signed(m.get(dest, 0), 16) & 0xFFFFFFFF
        elif op in (35, 37, 55, 30, 49):
            r[t] = m.get(dest, table.get(dest, 0)) if op != 49 else r[t]
        elif op in (43, 41, 63, 31, 57):
            m[dest] = b & (65535 if op == 41 else 0xFFFFFFFF)
        elif op == 0:
            f = x & 63
            if f == 0:
                r[rd] = (b << (x >> 6 & 31)) & 0xFFFFFFFF
            elif f in (10, 11):
                r[rd] = a if (b == 0) == (f == 10) else r[rd]
            elif f == 2:
                r[rd] = b >> (x >> 6 & 31)
            elif f == 26:
                if b:
                    q = int(signed(a) / signed(b))
                    hilo[:] = [(signed(a) - q * signed(b)) & 0xFFFFFFFF, q & 0xFFFFFFFF]
            elif f in (17, 19):
                hilo[(f - 17) // 2] = a
            elif f in (16, 18):
                r[rd] = hilo[(f - 16) // 2]
            elif f == 3:
                r[rd] = (signed(b) >> (x >> 6 & 31)) & 0xFFFFFFFF
            elif f == 24 and rd:
                r[rd] = (a * b) & 0xFFFFFFFF
            elif f in (33, 45):
                r[rd] = (a + b) & (0xFFFFFFFFFFFFFFFF if f == 45 else 0xFFFFFFFF)
            elif f == 60:
                r[rd] = (b << (32 + (x >> 6 & 31))) & 0xFFFFFFFFFFFFFFFF
            elif f == 35:
                r[rd] = (a - b) & 0xFFFFFFFF
            elif f == 37:
                r[rd] = a | b
            elif f in (42, 43):
                r[rd] = int((signed(a) < signed(b)) if f == 42 else (a < b))
            else:
                raise ValueError(hex(p), hex(x))
        else:
            raise ValueError(hex(p), hex(x))
        r[0] = 0
        return p + 4

    for _ in range(250000):
        if not pc:
            break
        pc = step(pc)
    else:
        raise RuntimeError("step budget exhausted")
    return (
        r[2],
        calls,
        dict((k, v) for k, v in m.items() if not (0x7FF000 <= k <= 0x800800)),
    )
