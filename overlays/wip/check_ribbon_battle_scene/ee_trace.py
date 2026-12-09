"""Bounded EE execution for the instruction subset used by the retail and compiled ribbon battle controllers."""

import struct
from binding import signed, callback, arity


def stream(raw, base):
    return {base + 4 * i: x[0] for i, x in enumerate(struct.iter_unpack("<I", raw))}


def execute(code, entry, syms, cfg, initial, table):
    fcc = [False]
    vu = [0] * 32
    hilo = [0, 0]
    hilo1 = [0, 0]
    fp = [0] * 32
    r = [0] * 32
    r[4] = cfg["arg"]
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
        if op in (3, 2) or (op == 0 and (x & 63) == 9):
            to = a if op == 0 else (x & 0x3FFFFFF) * 4
            if op == 0:
                op = 3
            step(p + 4)
            if to in fu:
                name, n = fu[to]
                args = r[4 : 4 + n]
                words = {
                    "openDraw": 4,
                    "closeDraw": 1,
                    "closeNode": 1,
                    "closeA": 1,
                    "closeB": 1,
                    "closeRibbon": 1,
                    "closePass": 1,
                    "unlinkDrift": 1,
                    "unlinkSpin": 1,
                    "startChild": 2,
                    "spinLink": 2,
                    "driftLink": 2,
                    "linkA": 4,
                    "linkB": 4,
                    "initRibbon": 5,
                    "initPass": 3,
                    "initNode": 2,
                    "initRotation": 2,
                    "unlinkTransform": 1,
                    "setupTransform": 6,
                    "stopEmitter": 1,
                    "makeEmitter": 6,
                    "initEffect": 6,
                    "modeEffect": 2,
                    "closeFirst": 1,
                    "closeSecond": 1,
                    "closeOwner": 1,
                }.get(name)
                if words:
                    args = [m.get(r[4] + 4 * i, 0) for i in range(words)]
                if name == "initEffect":
                    m[args[0] + 0x2C] = 0x9180
                if name == "copyVec":
                    for i in range(4):
                        m[r[4] + 4 * i] = m.get(
                            r[5] + 4 * i, table.get(r[5] + 4 * i, 0)
                        )
                if name == "sample":
                    for i in range(4):
                        m[r[5] + 4 * i] = 0x41200000 + i
                if name in ("waitMotion", "battleMode", "getResource"):
                    r[2] = cfg[name]
                if name == "spawnActor":
                    r[2] = 0x5501
                if name == "randInt":
                    r[2] = 0x12345678
                if name == "randFloat":
                    fp[0] = 0x3F350000
                if name == "poll":
                    r[2] = int(sum(k == "poll" for k, v in calls) < cfg["polls"])
                if name == "listCharacters":
                    m[r[5]] = 4
                    r[2] = 0x550000
                    args = [args[0], "count"]
                work = m[cfg["arg"] + 4]
                observation = (
                    m.get(syms["phase"], 0),
                    m[work + 0x2A18],
                    m[work + 0x2A28],
                )
                # Each of the two attachment calls receives a rebuilt stack message.
                if name == "linkA":
                    for i in range(4):
                        m[r[4] + 4*i] = 0xD0000000 + i
                calls.append((name, args + [observation]))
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
                    1: signed(a) >= 0 if t in (1, 3) else signed(a) < 0,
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
            if take or (op < 20 and not (op == 1 and t in (2, 3))):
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
        elif op == 54:
            vu[t] = [m.get(dest + 4 * i, table.get(dest + 4 * i, 0)) for i in range(4)]
        elif op == 62:
            for i, v in enumerate(vu[t]):
                m[dest + 4 * i] = v
        elif x == 0x4BC1133C:
            vu[1][:3] = vu[2][:3]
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
        elif op == 36:
            r[t] = (m.get(dest & ~3, table.get(dest & ~3, 0)) >> (8 * (dest & 3))) & 255
        elif op in (40, 41):
            word = dest & ~3
            shift = 8 * (dest & 3)
            mask = 255 if op == 40 else 65535
            m[word] = (m.get(word, table.get(word, 0)) & ~(mask << shift)) | (
                (b & mask) << shift
            )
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
        elif op == 28 and x & 63 == 24:
            r[rd] = (a * b) & 0xFFFFFFFF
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
