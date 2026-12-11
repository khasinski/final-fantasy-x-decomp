"""Compare full retail and linked shard updates with deterministic callback fixtures for both placements."""

import re, struct, math, subprocess, tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]


def parse(f):
    return {
        int(a, 16): (op, args.split(",") if args else [])
        for a, op, args in re.findall(
            r"(?m)^\s*([0-9a-f]+):\s+[0-9a-f]{8}[ \t]+(\S+)[ \t]*([^\n]*)", f
        )
    }


def signed(x):
    return ((x & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000


def bits(x):
    return int.from_bytes(struct.pack("<f", x), "little")


def fl(x):
    return struct.unpack("<f", struct.pack("<I", x & 0xFFFFFFFF))[0]


def run(code, variant, cid):
    sp, node, obj = 0x800000, 0x100000, 0x200000
    R = {"zero": 0, "sp": sp, "ra": 0, "a0": node, "a1": 0}
    M = {}
    V = [[0] * 4 for _ in range(32)]
    V[0][3] = bits(1.0)
    q = 0

    def put(a, n, v):
        for i in range(n):
            M[(a + i) & 0xFFFFFFFF] = (v >> (8 * i)) & 255

    def get(a, n):
        return sum(M.get((a + i) & 0xFFFFFFFF, 0x5A) << (8 * i) for i in range(n))

    def loc(s):
        off, r = re.fullmatch(r"(-?\d+)\((\w+)\)", s).groups()
        return R[r] + int(off)

    def vr(s):
        return int(re.search(r"vf(\d+)", s)[1])

    put(0x1B0BD58 if cid == 9209 else 0x1B0A478, 4, obj)
    put(obj + (0x62A4 if cid == 9209 else 0x6284), 4, variant)
    F = {}
    trace = []
    pc = min(code)
    Q = 0
    for i in range(4):
        put(obj + 0x9F0 + 4 * i, 4, bits(i + 1.5))
    for i in range(100):
        a = obj + 0xA00 + i * 208
        for off in range(0, 160, 4):
            put(a + off, 4, bits(((i * 3 + off) % 13 - 6) * 0.85))
        for off, v in [
            (160, 21),
            (164, (i % 4) * 6),
            (168, i % 3),
            (172, i % 4),
            (176, 84),
            (180, (10, 11, 50, 51, 84)[i % 5]),
            (184, 84 + i),
            (188, 99 + i),
            (192, i % 4),
            (196, i ^ 5),
        ]:
            put(a + off, 4, v)
    picks = iter(
        ([0, 12, 52, 68], [8, 24, 44, 64], [4, 24, 28, 44], [0, 2, 4, 6])[variant]
    )
    n_alloc = 0

    def step(p):
        nonlocal Q, n_alloc
        op, A = code[p]
        d = A[0] if A else ""
        b = A[1] if len(A) > 1 else ""
        c = A[2] if len(A) > 2 else ""

        if op in ("bc1t", "bc1tl", "bc1f", "bc1fl", "bgtzl", "blezl", "beql"):
            if op.startswith("bc"):
                take = R["cc"] == ("t" in op)
            elif op == "beql":
                take = R[d] == R[b]
            elif op == "bgtzl":
                take = signed(R[d]) > 0
            else:
                take = signed(R[d]) <= 0
            if take or not op.endswith("l"):
                step(p + 4)
            return int(A[-1], 0) if take else p + 8
        if op in ("c.olt.s", "c.lt.s"):
            R["cc"] = fl(F[d]) < fl(F[b])
            return p + 4
        if op == "mov.s":
            F[d] = F[b]
            return p + 4
        if op == "neg.s":
            F[d] = F[b] ^ 0x80000000
            return p + 4
        if op in ("div", "div1"):
            x, y = signed(R[b]), signed(R[c])
            z = int(x / y)
            R["lo" + op[3:]] = z & 0xFFFFFFFF
            R["hi" + op[3:]] = (x - y * z) & 0xFFFFFFFF
            return p + 4
        if op in ("mflo", "mflo1", "mfhi", "mfhi1"):
            R[d] = R[op[2:]]
            return p + 4
        if op == "mult1":
            R[d] = (R[b] * R[c]) & 0xFFFFFFFF
            return p + 4
        if op in (
            "bgez",
            "beqz",
            "bnez",
            "blez",
            "bgtz",
            "b",
            "beqzl",
            "bnezl",
            "bnel",
            "beq",
            "bne",
        ):
            r = R.get(d, 0)
            take = (
                op == "b"
                or op == "bnez"
                and r != 0
                or op == "beqz"
                and r == 0
                or op == "blez"
                and signed(r) <= 0
                or op == "bgtz"
                and signed(r) > 0
            )
            if op == "bgez":
                take = signed(r) >= 0
            if op == "bnezl":
                take = r != 0
            if op == "beqzl":
                take = r == 0
            if op in ("beq", "bne", "bnel"):
                take = (r == R[b]) == (op == "beq")
            if take or op not in ("beqzl", "bnezl", "bnel"):
                step(p + 4)
            return int(A[-1], 0) if take else p + 8
        if op in ("j", "jal"):
            step(p + 4)
            t = int(d, 0)

            a = R["a0"]

            if cid == 9650:
                t = CALLEES.get(t, t)
            args = ()
            if t == 0x1B06088:
                args = (a, R["a1"])
            elif t in (0x1B01370, 0x1B01498):
                pass
            elif t == 0x2B49A0:
                args = (a, R["a1"], R["a2"])
                R["v0"] = 0x130000 + 256 * R["a1"] + 16 * R["a2"]
                put(R["v0"], 8, R["v0"] * 0x12345567)
            elif t in (0x2DD128, 0x2DD1C8, 0x2DD270, 0x2DD318):
                if t == 0x2DD128:
                    vals = [bits(float(j % 5 == 0)) for j in range(16)]
                else:
                    vals = [get(R["a1"] + 4 * j, 4) for j in range(16)]
                    args = (tuple(vals), F["$f12"])
                    vals[t % 3] ^= F["$f12"]
                for j, v in enumerate(vals):
                    put(a + 4 * j, 4, v)
            elif t == 0x1B015B0:
                args = (
                    a,
                    R["a1"],
                    tuple(get(R["a2"] + 4 * j, 4) for j in range(16)),
                    tuple(get(R["a3"] + 4 * j, 4) for j in range(16)),
                    R["t0"],
                    R["t1"],
                    R["t2"],
                    R["t3"],
                    get(R["sp"], 4),
                    get(R["sp"] + 8, 4),
                    F["$f12"],
                    F["$f13"],
                )
            elif t == 0x2EFD78:
                R["v0"] = next(picks)
            elif t == 0x1B0B288:
                n_alloc += 1
                R["v0"] = (
                    0 if variant == 2 and n_alloc % 2 else 0x350000 + 256 * n_alloc
                )
                if R["v0"]:
                    slot = R["v0"]
                    for off, value in ((0x40, bits(1.0)), (0x48, 0), (0x54, 0),
                                       (0x58, 0), (0x60, 0), (0x64, 0x80808080),
                                       (0x68, 0x80808080), (0x6C, 1)):
                        put(slot + off, 4, value)
                    put(slot + 0x70, 2, 0)
            elif t == 0x1B07BD8:
                args = (a, R["a1"])
                R["v0"] = 0x345000 + R["a1"] * 4
                put(R["v0"], 4, R["v0"] * 2)
            elif t == 0x1B08A10:
                args = (a, R["a1"])
                assert a == 0x350000 + 256 * n_alloc + 0x30
                put(a, 4, R["a1"])
                put(a + 4, 4, 1)
                put(a + 8, 2, -1)
                put(a + 10, 2, 512)
            elif t in (0x2B3DB0, 0x2B3DF8):
                args = (F["$f12"],)
                F["$f0"] = bits(fl(F["$f12"]) * 0.15625)
            else:
                raise ValueError(hex(t))
            trace.append((t, tuple(args)))
            return R["ra"] if op == "j" else p + 8
        if op == "jr":
            step(p + 4)
            return R[d]
        if op in ("sll", "sra"):
            R[d] = (
                ((R[b] << int(c, 0)) & 0xFFFFFFFF)
                if op == "sll"
                else signed(R[b]) >> int(c, 0)
            )
        elif op == "move":
            R[d] = R.get(b, 0)
        elif op == "movz":
            if not R[c]:
                R[d] = R[b]
        elif op == "lui":
            R[d] = int(b, 0) << 16
        elif op == "li":
            R[d] = int(b, 0)
        elif op in ("slti", "sltiu"):
            R[d] = int(
                (signed(R[b]) if op == "slti" else R[b] & 0xFFFFFFFF) < int(c, 0)
            )
        elif op == "slt":
            R[d] = int(signed(R[b]) < signed(R[c]))
        elif op == "mult":
            R[d] = (R[b] * R[c]) & 0xFFFFFFFF
        elif op == "andi":
            R[d] = R[b] & int(c, 0)
        elif op == "mtlo":
            R["lo"] = R.get(d, 0)
        elif op == "madd":
            R[d] = R["lo"] = (R["lo"] + R[b] * R[c]) & 0xFFFFFFFF
        elif op in ("addu", "addiu", "subu", "and", "or", "ori", "xori"):
            x = R.get(b, 0)
            y = R.get(c, 0) if not re.match(r"^[-0-9]", c) else int(c, 0)
            R[d] = {
                "addu": x + y,
                "addiu": x + y,
                "subu": x - y,
                "and": x & y,
                "or": x | y,
                "ori": x | y,
                "xori": x ^ y,
            }[op] & 0xFFFFFFFF
        elif op in ("lbu", "lh", "lhu", "lw", "ld", "lwc1", "lqc2"):
            a = loc(b)
            if op == "lqc2":
                V[vr(d)] = [get(a + 4 * i, 4) for i in range(4)]
            elif op == "lwc1":
                F[d] = get(a, 4)
            else:
                R[d] = get(a, {"lbu": 1, "lh": 2, "lhu": 2, "lw": 4, "ld": 8}[op])
        elif op in ("sb", "sh", "sw", "sd", "sq", "swc1", "sqc2"):
            a = loc(b)
            if op == "sqc2":
                for i, x in enumerate(V[vr(d)]):
                    put(a + 4 * i, 4, x)
            elif op == "swc1":
                put(a, 4, F.get(d, 0))
            else:
                put(a, {"sb": 1, "sh": 2, "sw": 4, "sd": 8, "sq": 16}[op], R.get(d, 0))
        elif op == "por":
            R[d] = R.get(b, 0) | R.get(c, 0)
        elif op == "mtc1":
            F[b] = R.get(d, 0)
        elif op == "mfc1":
            R[d] = F[b]
        elif op == "cvt.s.w":
            F[d] = bits(signed(F[b]))
        elif op == "div.s":
            F[d] = bits(fl(F[b]) / fl(F[c]) if fl(F[c]) else 3.402823466e38)
        elif op == "trunc.w.s":
            F[d] = int(fl(F[b])) & 0xFFFFFFFF
        elif op in ("add.s", "sub.s", "mul.s"):
            x, y = fl(F[b]), fl(F[c])
            F[d] = bits({"add.s": x + y, "sub.s": x - y, "mul.s": x * y}[op])
        elif op in ("nop", "vwaitq"):
            pass
        elif op == "qmtc2":
            V[vr(b)] = [R.get(d, 0), 0, 0, 0]
        elif op == "c2":
            Q = math.sqrt(fl(V[30][0]))
        elif op == "vdiv":
            Q = 1 / fl(V[30][1])
        elif op.startswith("v"):
            name, mask = op.split(".")
            left = V[vr(b)]
            right = V[vr(c)] if c != "$Q" else [bits(Q)] * 4
            dst = V[vr(d)].copy()
            for k, ch in enumerate("xyzw"):
                if ch not in mask:
                    continue
                x = fl(left[k])
                y = fl(
                    right["xyzw".index(name[-1])] if name[-1] in "xyzw" else right[k]
                )
                dst[k] = bits(
                    x - y
                    if name.startswith("vsub")
                    else x * y
                    if name.startswith("vmul")
                    else x + y
                )
            V[vr(d)] = dst
        else:
            raise ValueError(hex(p), op, A)
        R["zero"] = 0
        return p + 4

    for _ in range(250000):
        if not pc:
            break
        pc = step(pc)
    else:
        raise RuntimeError("step budget exhausted")
    for target, args in trace:
        if target != 0x1B08A10:
            continue
        animation, stream = args
        slot = animation - 0x30
        kind = (stream // 2 - 0x345000) // 4
        assert kind in (0, 1)
        assert get(animation, 4) == stream and get(animation + 4, 4) == 1
        assert get(animation + 8, 4) == 0x0200ffff
        assert 0.0 < fl(get(slot + 0x3c, 4)) < 1.0 and get(slot + 0x40, 4) == bits(1.0)
        assert get(slot + 0x1c, 4) == bits(fl(bits(math.pi)) * 0.15625)
        assert get(slot + 0x4c, 4) == (19 if kind else 32)
        assert get(slot + 0x50, 4) == 0 and get(slot + 0x6c, 4) == 1
        assert get(slot + 0x68, 4) == (0x80808080 if kind else 0x40808080)
        assert get(slot + 0x70, 2) == (0 if kind else 1)
    out = tuple(
        (a, v) for a, v in sorted(M.items()) if a < sp - 10000 or a >= sp + 10000
    )
    return trace, out


def command(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def disassemble(blob, base):
    return parse(
        command(
            "mipsel-linux-gnu-objdump",
            "-z",
            "-D",
            "-b",
            "binary",
            "-mmips:5900",
            "-EL",
            "--adjust-vma=" + hex(base),
            blob,
        )
    )


CALLEES = {
    0x01B00E80: 0x01B01370,
    0x01B00FA8: 0x01B01498,
    0x01B010C0: 0x01B015B0,
    0x01B04C40: 0x01B06088,
    0x01B06790: 0x01B07BD8,
    0x01B075C8: 0x01B08A10,
    0x01B09E40: 0x01B0B288,
}


def main():
    for cid, entry in ((9209, 0x1B03BE8), (9650, 0x1B02A08)):
        source = ROOT / ("overlays/group11/%05d/ovl_%05d_update_shards.c" % (cid, cid))
        data = (
            ROOT / ("build/overlay-audit/overlay-group11-file%05d.bin" % cid)
        ).read_bytes()
        # Both registered constructors write the 12-byte player and stop at
        # its timer. The next word at slot+0x3c belongs to the emitter.
        ctor = 0x8a10 if cid == 9209 else 0x75c8
        assert struct.unpack_from("<8I", data, ctor) == (
            0x24030001, 0x2406ffff, 0x24020200, 0xac850000,
            0xa482000a, 0xac830004, 0x03e00008, 0xa4860008,
        )
        with tempfile.TemporaryDirectory() as tmp:
            d = Path(tmp)
            command(
                "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc",
                "-O2",
                "-G0",
                "-g0",
                "-Iinclude",
                "-c",
                source,
                "-o",
                d / "source.o",
            )
            command("mipsel-linux-gnu-objcopy", d / "source.o", d / "unit.o")
            names = [
                k
                for k in command("mipsel-linux-gnu-nm", "-u", d / "unit.o").split()
                if k != "U"
            ]
            script = d / "unit.ld"
            script.write_text(
                "SECTIONS {. = %s; .text : { *(.text) } /DISCARD/ : { *(*) }}\n"
                % hex(entry)
                + "\n".join(f"{name} = 0x{name.split('_')[1]};" for name in names)
            )
            command(
                "mipsel-linux-gnu-ld",
                "-T",
                script,
                "-EL",
                d / "unit.o",
                "-o",
                d / "unit.elf",
            )
            command(
                "mipsel-linux-gnu-objcopy",
                "-O",
                "binary",
                "-j",
                ".text",
                d / "unit.elf",
                d / "unit.bin",
            )
            ret = d / "ret.bin"
            start = entry - 0x1B00000
            ret.write_bytes(data[start : start + 2360])
            a, b = [disassemble(f, entry) for f in (ret, d / "unit.bin")]
        materials = set()
        draws = 0
        expiry = 0
        for i in range(4):
            l, r = run(a, i, cid), run(b, i, cid)
            draws += sum(t == 0x1B015B0 for t, _ in l[0])
            materials.update(args[1] for t, args in l[0] if t == 0x1B07BD8)
            expiry += sum(t == 0x1B06088 for t, _ in l[0])
            assert sum(t == 0x2EFD78 for t, _ in l[0]) == 4
            assert l == r, (cid, i)
        assert materials == {0, 1} and draws == 364 and expiry == 1
        print(
            f"{cid:05}: four paired 100-shard runs, {draws} matching draw calls and both particle materials passed"
        )


if __name__ == "__main__":
    main()
