"""Bounded instruction reader for the shard drawer. Only external calls are stubbed."""

from collections import defaultdict
import re, struct


def bits(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def fl(x):
    return struct.unpack("<f", struct.pack("<I", x & 0xFFFFFFFF))[0]


def sx(x, b):
    return ((x & ((1 << b) - 1)) ^ (1 << (b - 1))) - (1 << (b - 1))


def execute(cid, code, groups, *, change_texture_on_dma=False):
    sp = 0x800000
    mesh = 0x180000
    other = 0x190000
    proj = 0x200000
    R = defaultdict(
        int,
        sp=sp,
        a0=mesh,
        a1=other,
        a2=0x300000,
        a3=0x300040,
        t0=0x1234567887654321,
        t1=0xFEDCBA9801234567,
        t2=13,
        t3=27,
    )
    F = defaultdict(int, {"$f12": bits(0.25), "$f13": bits(-0.5)})
    M = {}
    V = [[0] * 4 for _ in range(32)]
    V[0][3] = bits(1)
    acc = [0.0] * 4
    trace = []
    sticky = 0
    cc = False

    def put(a, n, v):
        for j in range(n):
            M[(a + j) & 0xFFFFFFFF] = (v >> (8 * j)) & 255

    def get(a, n):
        return sum(M.get((a + j) & 0xFFFFFFFF, 0x5A) << (8 * j) for j in range(n))

    def loc(b):
        off, r = re.fullmatch(r"(-?\d+)\((\w+)\)", b).groups()
        return R[r] + int(off)

    def vf(r):
        return int(re.search(r"vf(\d+)", r)[1])

    put(sp, 4, 91)
    put(sp + 8, 4, 7)
    for base in (R["a2"], R["a3"]):
        for j in range(16):
            put(base + 4 * j, 4, bits(1 if j % 5 == 0 else 0.125))
    pts = [(10, 20, 1, 1.0), (30, 20, 2, 0.75), (12, 32, 3, 0.5), (-1, 20, 1, 1.0)]
    for m in (mesh, other):
        for off, val in ((4, 0x100), (8, 0x2000), (12, 0x2100)):
            put(m + off, 4, val)
        put(m + 16, 2, sum(n for kind, n, mode in groups))
        put(m + 18, 2, len(pts))
        a = m + 0x100
        for g, (kind, n, mode) in enumerate(groups):
            put(a + 1, 1, kind)
            put(a + 2, 2, n)
            put(a + 8, 8, 0x4546474812345678 + g)
            a += 16
            if kind != 3:
                continue
            for i in range(n):
                ids = (
                    (0, 1, 2)
                    if mode == "draw" or mode == "mix" and i % 3 == 0
                    else (0, 2, 1)
                    if mode == "wind" or mode == "mix" and i % 3 == 1
                    else (3, 1, 2)
                )
                for k, idx in enumerate(ids):
                    put(a + 12 + 2 * k, 2, idx)
                    put(a + 32 + 2 * k, 2, k)
                    put(
                        a + 20 + 4 * k,
                        2,
                        (i - 5) * 200 + 15 * k + (32 if m == other else 0),
                    )
                    put(a + 22 + 4 * k, 2, 230 * k - 720 + (73 if m == other else 0))
                a += 40
        for i in range(9):
            put(m + 0x2100 + i * 2, 2, 300 * i - 250)

    def call(t):
        nonlocal sticky
        a, b = R["a0"], R["a1"]
        args = ()
        if t == 0x2DA610:
            args = (a, b)
        elif t == 0x2DB6D8:
            args = (a,)
            R["v0"] = 0x1234
        elif t in (0x1B063F8, 0x1B04FB0):
            for d in (a, b):
                for i in range(16):
                    put(d + 4 * i, 4, bits(float(i % 5 == 0)))
        elif t in (0x1B06BE0, 0x1B05798):
            for d in (a, b):
                for i in range(4):
                    put(d + 4 * i, 4, bits(i * 0.5))
        elif t == 0x1038F8:
            R["v0"] = proj
        elif t in (0x1B01548, 0x1B01058):
            args = (a, b, R["a2"], R["a3"], tuple(tuple(v) for v in V[1:5]))
            for i, pt in enumerate(pts):
                for j, x in enumerate(pt):
                    put(b + 16 * i + 4 * j, 4, bits(x))
        elif t == 0x2DBA28:
            if change_texture_on_dma:
                put(mesh + 0x108, 8, 0xDEADBEEFCAFEBABE)
            base = b & 0x7FFFFFFF
            length = get(base, 4) & 65535
            assert length and length <= 340
            args = (a, base, bytes(get(base + j, 1) for j in range(16 * (length + 1))))
        else:
            raise ValueError(hex(t))
        trace.append((t, args))

    def step(p):
        nonlocal cc, sticky, acc
        op, A = code[p]
        d, b, c = (A + ["", "", ""])[:3]
        x = R[b]
        if op == "jr":
            step(p + 4)
            return R[d]
        if op in ("j", "jal"):
            step(p + 4)
            call(int(d, 0))
            return R["ra"] if op == "j" else p + 8
        if op in (
            "bc1t",
            "bc1tl",
            "bc1f",
            "bc1fl",
            "b",
            "bgez",
            "bgtz",
            "blez",
            "beqzl",
            "beqz",
            "bnezl",
            "bnez",
            "beq",
            "bne",
            "bnel",
        ):
            r = R[d]
            take = (
                cc == ("t" in op)
                if op.startswith("bc")
                else {
                    "b": True,
                    "bgez": sx(r, 32) >= 0,
                    "bgtz": sx(r, 32) > 0,
                    "blez": sx(r, 32) <= 0,
                    "beqz": r == 0,
                    "beqzl": r == 0,
                    "bnezl": r != 0,
                    "bnez": r != 0,
                    "beq": r == R[b],
                    "bne": r != R[b],
                    "bnel": r != R[b],
                }[op]
            )
            if take or not op.endswith("l"):
                step(p + 4)
            return int(A[-1], 0) if take else p + 8
        if op in ("lw", "lwu", "lh", "lhu", "lb", "lq", "ld", "lwc1", "lqc2"):
            n = {
                "lw": 4,
                "lwu": 4,
                "lh": 2,
                "lhu": 2,
                "lb": 1,
                "lq": 16,
                "ld": 8,
                "lwc1": 4,
                "lqc2": 16,
            }[op]
            v = get(loc(b), n)
            if op == "lwc1":
                F[d] = v
            elif op == "lqc2":
                V[vf(d)] = [(v >> (32 * j)) & 0xFFFFFFFF for j in range(4)]
            else:
                R[d] = sx(v, n * 8) if op in ("lh", "lb") else v
        elif op in ("sd", "sw", "sq", "swc1", "sqc2"):
            v = (
                F[d]
                if op == "swc1"
                else sum(v << (32 * j) for j, v in enumerate(V[vf(d)]))
                if op == "sqc2"
                else R[d]
            )
            put(loc(b), {"sd": 8, "sw": 4, "sq": 16, "swc1": 4, "sqc2": 16}[op], v)
        elif op == "li":
            R[d] = int(b, 0)
        elif op == "lui":
            R[d] = int(b, 0) << 16
        elif op in (
            "ori",
            "xori",
            "andi",
            "addiu",
            "sll",
            "sra",
            "dsll",
            "dsll32",
            "slti",
            "sltiu",
        ):
            n = int(c, 0)
            if op == "ori":
                R[d] = x | n
            elif op == "xori":
                R[d] = x ^ n
            elif op == "andi":
                R[d] = x & n
            elif op == "addiu":
                R[d] = (x + n) & 0xFFFFFFFF
            elif op == "sll":
                R[d] = (x << n) & 0xFFFFFFFF
            elif op == "sra":
                R[d] = sx(x, 32) >> n
            elif op in ("dsll", "dsll32"):
                R[d] = (x << (n + (32 if op == "dsll32" else 0))) & 0xFFFFFFFFFFFFFFFF
            else:
                R[d] = int((sx(x, 32) if op == "slti" else x) < n)
        elif op in ("move", "movz", "movn"):
            if op == "move" or (R[c] == 0) == (op == "movz"):
                R[d] = x
        elif op in ("or", "por"):
            R[d] = x | R[c]
        elif op == "slt":
            R[d] = int(sx(x, 32) < sx(R[c], 32))
        elif op == "addu":
            R[d] = (x + R[c]) & 0xFFFFFFFF
        elif op == "subu":
            R[d] = (x - R[c]) & 0xFFFFFFFF
        elif op == "mult":
            R[d] = x * R[c] & 0xFFFFFFFF
        elif op == "madd":
            R[d] = (R["lo"] + x * R[c]) & 0xFFFFFFFF
        elif op == "mtlo":
            R["lo"] = R[d]
        elif op == "mflo":
            R[d] = R["lo"]
        elif op == "div":
            R["lo"] = int(sx(x, 32) / sx(R[c], 32))
        elif op == "pextlw":
            y = R[c]
            R[d] = (
                (y & 0xFFFFFFFF)
                | ((x & 0xFFFFFFFF) << 32)
                | (((y >> 32) & 0xFFFFFFFF) << 64)
                | (((x >> 32) & 0xFFFFFFFF) << 96)
            )
        elif op == "mov.s":
            F[d] = F[b]
        elif op == "mtc1":
            F[b] = R[d] & 0xFFFFFFFF
        elif op == "mfc1":
            R[d] = F[b]
        elif op == "c.lt.s":
            cc = fl(F[d]) < fl(F[b])
        elif op == "qmtc2":
            V[vf(b)] = [(R[d] >> (32 * j)) & 0xFFFFFFFF for j in range(4)]
        elif op == "ctc2":
            if b == "$vi16":
                sticky = 0
        elif op == "cfc2":
            R[d] = sticky
        elif op in ("nop", "vnop"):
            pass
        elif op.startswith("v"):
            name, mask = op.split(".")
            dst = None if "ACC" in d else V[vf(d)]
            if name in ("vftoi4", "vitof12"):
                for j in range(4):
                    dst[j] = (
                        int(fl(V[vf(b)][j]) * 16) & 0xFFFFFFFF
                        if name == "vftoi4"
                        else bits(sx(V[vf(b)][j], 32) / 4096)
                    )
            else:
                l = list(map(fl, V[vf(b)]))
                r = list(map(fl, V[vf(c)]))
                idx = "xyzw".find(name[-1])
                for j, ch in enumerate("xyzw"):
                    if ch not in mask:
                        continue
                    y = r[idx] if idx >= 0 else r[j]
                    if name == "vopmula":
                        acc[j] = l[(j + 1) % 3] * r[(j + 2) % 3]
                        continue
                    if name == "vopmsub":
                        z = acc[j] - l[(j + 1) % 3] * r[(j + 2) % 3]
                    elif name.startswith("vmula"):
                        acc[j] = l[j] * y
                        continue
                    elif name.startswith("vmadda"):
                        acc[j] += l[j] * y
                        continue
                    elif name.startswith("vmadd"):
                        z = acc[j] + l[j] * y
                    elif name.startswith("vmul"):
                        z = l[j] * y
                    elif name == "vsub":
                        z = l[j] - y
                        sticky |= 0x80 if z < 0 else 0
                    elif name == "vadd":
                        z = l[j] + y
                    else:
                        raise ValueError(op)
                    dst[j] = bits(z)
        else:
            raise ValueError(hex(p), op, A)
        R["zero"] = 0
        return p + 4

    pc = min(code)
    for _ in range(250000):
        if not pc:
            break
        pc = step(pc)
    else:
        raise AssertionError("step budget exhausted")
    return trace


def exercise(cid, a, b):
    cases = [
        [],
        [(3, 1, "wind")],
        [(3, 1, "clip")],
        [(3, 1, "draw")],
        [(3, 9, "draw")],
        [(3, 10, "draw")],
        [(3, 11, "draw")],
        [(3, 23, "draw")],
        [(3, 32, "mix")],
        [(3, 6, "draw"), (3, 8, "draw")],
        [(2, 5, "skip"), (3, 11, "draw")],
        [(3, 3, "mix"), (2, 2, "skip"), (3, 23, "draw")],
    ]
    for groups in cases:
        l = execute(cid, a, groups)
        r = execute(cid, b, groups)
        assert l == r, (
            cid,
            groups,
            [(i, x[0], y[0]) for i, (x, y) in enumerate(zip(l, r)) if x != y],
        )
        pkts = [args for t, args in l if t == 0x2DBA28]
        counts = []
        for kind, n, mode in groups:
            accepted = (
                0
                if kind != 3 or mode in ("clip", "wind")
                else (n + 2) // 3
                if mode == "mix"
                else n
            )
            counts.extend(
                [10] * (accepted // 10) + ([accepted % 10] if accepted % 10 else [])
            )
        assert len(pkts) == len(counts), (cid, groups, len(pkts), counts)
        for i, ((ch, base, payload), n) in enumerate(zip(pkts, counts)):
            assert ch == 0x1234 and base == 0x70000000 + (i % 2) * 0x2000
            assert len(payload) == 16 * (34 * n + 1)
            assert int.from_bytes(payload[:4], "little") == 0x70000000 | 34 * n
        # Decode a complete first accepted triangle independently of the EE stores.
        if groups == [(3, 1, "draw")]:
            face = pkts[0][2][16:]
            q = lambda i: face[i * 16 : (i + 1) * 16]
            assert struct.unpack("<QQ", q(0)) == (0xB02DC00000008003, 0x04124124126E)
            for k, (tex, alpha, rgb) in enumerate(
                (
                    (0x4546474812345678, 13, (128, 128, 128)),
                    (0x1234567887654321, 27, (71, 64, 128)),
                    (0xFEDCBA9801234567, 91, (128, 128, 128)),
                )
            ):
                start = 1 + k * 11
                assert struct.unpack("<QQ", q(start)) == (
                    (0x8000000044 if k == 0 else 0x8000000048),
                    66,
                )
                assert struct.unpack_from("<Q", q(start + 1))[0] == tex
                for j, (x, y, z, recip) in enumerate(
                    ((10, 20, 1, 1.0), (30, 20, 2, 0.75), (12, 32, 3, 0.5))
                ):
                    base = start + 2 + 3 * j
                    if k == 0:
                        st = ((-1000 + 15 * j) / 4096, (230 * j - 720) / 4096)
                    elif k == 1:
                        st = (
                            (-1000 + 15 * j + 32) / 4096 + 0.25,
                            (230 * j - 720 + 73) / 4096 - 0.5,
                        )
                    else:
                        nx, ny, nz = (
                            (300 * (j * 3 + i) - 250) / 4096 for i in range(3)
                        )
                        st = (
                            (nx + 0.125 * (ny + nz + 1) + 1) * 0.5,
                            (ny + 0.125 * (nx + nz + 1) + 1) * 0.5,
                        )
                    assert struct.unpack("<4f", q(base)) == (
                        st[0] * recip,
                        st[1] * recip,
                        recip,
                        0,
                    )
                    assert struct.unpack("<4I", q(base + 1)) == (*rgb, alpha)
                    assert struct.unpack("<4i", q(base + 2)) == (
                        x * 16,
                        y * 16,
                        z * 16,
                        int(recip * 16),
                    )
    for code in (a, b):
        trace = execute(cid, code, [(3, 11, "draw")], change_texture_on_dma=True)
        textures = [
            int.from_bytes(args[2][48:56], "little")
            for target, args in trace if target == 0x2DBA28
        ]
        assert textures == [0x4546474812345678] * 2, (cid, textures)
    print(f"{cid}: {len(cases)} paired packet runs and the DMA texture-change case passed")
