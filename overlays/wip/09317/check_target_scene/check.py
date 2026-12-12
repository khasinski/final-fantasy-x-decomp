"""Compare the retail and compiled scene callback with isolated callees. Run in ffx-decomp. This checks callback arguments, written memory, and per-actor selection."""

import re, struct, math, subprocess, tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]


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


def run(
    code, state, frame, selected, response, actor_count, target_mask, selection=None
):
    sp, node, obj = 0x800000, 0x170000, 0x190000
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

    put(node, 4, 0x112230)
    put(node + 4, 4, obj)
    put(obj + 24, 4, state)
    put(obj + 44, 4, frame)
    put(obj + 48, 4, selected)
    for i in range(selected):
        put(obj + 0x220 + i * 4, 4, 0x1901000 + i * 0xA0)
    collection = 0x1B009F0
    put(collection + 0x520, 4, actor_count)
    list_count = actor_count
    if selection is not None:
        ids, listed, list_count = selection
    for i in range(actor_count):
        put(collection + 0x74 + 160 * i, 4, i if selection is None else ids[i])
        put(
            0x920000 + i,
            1,
            (i if target_mask >> i & 1 else 99) if selection is None else listed[i],
        )
    put(0x1B005D4, 4, actor_count)
    for i in range(actor_count):
        put(0x1B005E0 + i, 1, i)
    for i in range(4):
        put(0x1B00710 + 4 * i, 4, bits(i + 0.5))
    pc = min(code)
    F = {}
    trace = []
    Q = 0

    def step(p):
        nonlocal Q
        op, A = code[p]
        d = A[0] if A else ""
        b = A[1] if len(A) > 1 else ""
        c = A[2] if len(A) > 2 else ""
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
        if op == "jal":
            step(p + 4)
            t = int(d, 0)

            a = R["a0"]

            def words(*offsets):
                return tuple(get(a + off, 4) for off in offsets)

            # Only inspect fields consumed by each callback. Vector output
            # arguments are normalized independently of compiler stack slots.
            sizes = {
                0x4B18: 4,
                0x5430: 2,
                0x47C0: 4,
                0x4E48: 2,
                0x97E8: 2,
                0x9CB8: 2,
                0x69D8: 2,
                0x65E8: 2,
                0x6968: 2,
                0x6508: 1,
                0x68F8: 4,
                0x68C0: 2,
                0xA970: 6,
                0xCAD0: 6,
                0xC260: 6,
                0xC228: 2,
                0x6658: 3,
                0x53D0: 7,
                0x6818: 2,
                0x6BF0: 1,
                0x6AE8: 1,
                0xDB28: 1,
            }
            addr = t - 0x1B00000
            if addr in sizes:
                args = list(words(*range(0, 4 * sizes[addr], 4)))
                if addr == 0x6818 or addr == 0x68F8 and args[1] == 187:
                    idx = 1 if addr == 0x6818 else 2
                    marker = 0x404040
                    if addr == 0x6818:
                        for k in range(4):
                            put(args[idx] + k * 4, 4, marker + k)
                    args[idx] = tuple(get(args[idx] + k * 4, 4) for k in range(4))
                if addr == 0x6508:
                    put(a + 4, 4, response)
            elif addr == 0x6A48:
                args = words(0, 4, 8) + (get(a + 12, 1),)
            elif addr == 0x6268:
                args = words(0) + (get(a + 4, 1),)
            elif addr == 0x4DC8:
                args = words(0, 8) + (
                    get(a + 4, 1),
                    get(a + 12, 2),
                    get(a + 14, 2),
                    get(a + 16, 2),
                    get(a + 18, 1),
                )
            elif addr == 0x6310:
                args = words(0, 4, 8, 12, 20) + (get(a + 16, 1),)
            elif addr in (0x3268, 0x39E0, 0x2F70):
                args = (a, R["a1"], R["a2"])
            elif t == 0x1E53D0:
                args = (a,)
                put(R["a1"], 4, list_count)
                R["v0"] = 0x920000
            elif t == 0x1CE920:
                args = (a,)
                R["v0"] = (target_mask >> a) & 1
            elif t == 0x1B72F0:
                args = (a,)
                for k in range(4):
                    put(R["a1"] + 4 * k, 4, bits(a * 8 + k))
            elif t == 0x2DD0B0:
                args = (R["a1"],)
                put(a, 16, get(R["a1"], 16))
            else:
                raise ValueError(hex(t))
            trace.append((t, tuple(args)))
            return p + 8
        if op == "jr":
            step(p + 4)
            return 0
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

    for _ in range(10000):
        if not pc:
            break
        pc = step(pc)
    else:
        raise RuntimeError("step budget exhausted")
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


from itertools import product


def main():
    data = (ROOT / "build/overlay-audit/overlay-group11-file09317.bin").read_bytes()
    with tempfile.TemporaryDirectory() as tmp:
        d = Path(tmp)
        command(
            "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc",
            "-O2",
            "-G0",
            "-g0",
            "-Iinclude",
            "-Ioverlays",
            "-c",
            ROOT / "overlays/group11/09317/ovl_09317_target_scene.c",
            "-o",
            d / "kernel.o",
        )
        command("mipsel-linux-gnu-objcopy", d / "kernel.o", d / "fixed.o")
        syms = [
            s
            for s in command("mipsel-linux-gnu-nm", "-u", d / "fixed.o").split()
            if s != "U"
        ]
        resident = {
            "MsGetTargetList": 0x1E53D0,
            "MsGetChrBtlPos": 0x1B72F0,
            "MsEffectGetTargetFlag": 0x1CE920,
        }
        (d / "unit.ld").write_text(
            "SECTIONS {. = 0x1b03a58; .text : { *(.text) } /DISCARD/ : { *(*) }}\n"
            + "\n".join(
                f"{s} = {resident[s]};"
                if s in resident
                else f"{s} = 0x{s.split('_')[1]};"
                for s in syms
            )
        )
        command(
            "mipsel-linux-gnu-ld",
            "-EL",
            "-T",
            d / "unit.ld",
            d / "fixed.o",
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
        ret.write_bytes(data[0x3A58:0x443C])
        a, b = [disassemble(f, 0x1B03A58) for f in (ret, d / "unit.bin")]
    total = 0
    for args in product(
        [0, 10, 11, 12, 20, 21, 22, 30, 31, 32, 10000, 999],
        [0, 4, 5, 0x80000000, 0xFFFFFFFF],
        [0, 1, 3],
        [0, 1],
        [0, 3],
        [0, 3, 7],
    ):
        l, r = run(a, *args), run(b, *args)
        if l != r:
            print(
                args,
                next(((x, y) for x, y in zip(l[0], r[0]) if x != y), None),
                set(l[1]) - set(r[1]),
                set(r[1]) - set(l[1]),
            )
            raise SystemExit(1)
        total += 1
    print(total, "retail and linked C callback/global/state comparisons passed")
    total = 0
    for n in range(4):
        for ids in product((0, 1, -1), repeat=n):
            for listed in product((0, 1), repeat=n):
                for count in (-1, 0, 1, 2, 3):
                    args = (0, 0, 0, 0, n, 0, (ids, listed, count))
                    left, right = run(a, *args), run(b, *args)
                    assert left == right
                    memory = dict(right[1])

                    def read(addr):
                        return sum(memory[addr + i] << (8 * i) for i in range(4))

                    expected = [
                        0x1B00A10 + 160 * i
                        for i in range(n)
                        if count > 0 and ids[i] == listed[i]
                    ]
                    assert read(0x190030) == len(expected)
                    assert [
                        read(0x190220 + i * 4) for i in range(len(expected))
                    ] == expected
                    assert [
                        args for target, args in right[0] if target == 0x1B06268
                    ] == [(0x1B00A10 + 160 * i, 255) for i in range(n)]
                    total += 1
    print(total, "actor-selection and opacity comparisons passed")


if __name__ == "__main__":
    main()
