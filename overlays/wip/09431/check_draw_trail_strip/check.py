"""Compare the retail and compiled trail builders with a bounded EE instruction reader.

The resident vector copy transmits all 16 bytes. Matrix multiplication and the
final drawing callback are isolated, so the checks cover the generated OMD and
the arguments delivered to the renderer. Owner fixtures run the actual overlay
ring reservation and span query against a 64-slot backing buffer.
"""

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


def run(code, n, m, opacity, head=None, producer=None, adjacent_z=None):
    sp, node, source, p0, p1 = 0x800000, 0x170000, 0x190000, 0x900000, 0x930000
    root = 0x1B2E100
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

    if head is None:
        streams = ((p0, n + 1, 0), (p1, m + 1, n))
    else:
        base = 0x900000
        p0 = base + 16 * head
        p1 = base if m else base + 16 * (n + m)
        streams = ((base, 65, 0),)
    for address, length, first in streams:
        for i in range(length):
            j = first + i
            for lane, x in enumerate((j + 1, 3 - j, j * j + 4, 0.25 + j / 4)):
                put(address + i * 16 + 4 * lane, 4, bits(x))
    if adjacent_z is not None:
        put(0x900000 + 64 * 16 + 8, 4, bits(adjacent_z))
    packet_cursor = 0x123000
    put(0x1B00048, 4, packet_cursor)
    put(node + 992, 4, source)
    put(node + 1000, 4, bits(opacity))
    put(node + 1012, 4, 0x123456)
    put(node + 1016, 4, 0xFFAABBCC)
    put(source + 38, 2, n + m)
    pc = min(code)
    F = {}
    draws = []
    Q = 0
    if producer:
        code = code | producer

    def helper(entry, arg):
        R["a0"] = arg
        for _ in range(128):
            entry = step(entry)
            if not entry:
                return
        raise AssertionError("ring helper exceeded its instruction budget")

    def step(p):
        nonlocal Q
        op, A = code[p]
        d = A[0] if A else ""
        b = A[1] if len(A) > 1 else ""
        c = A[2] if len(A) > 2 else ""
        if op in ("beqz", "bnez", "blez", "blezl", "bgtz", "b", "beqzl", "bnel", "beq", "bne"):
            r = R.get(d, 0)
            take = (
                op == "b"
                or op == "bnez"
                and r != 0
                or op == "beqz"
                and r == 0
                or op in ("blez", "blezl")
                and signed(r) <= 0
                or op == "bgtz"
                and signed(r) > 0
            )
            if op == "beqzl":
                take = r == 0
            if op in ("beq", "bne", "bnel"):
                take = (r == R[b]) == (op == "beq")
            if take or op not in ("beqzl", "bnel", "blezl"):
                step(p + 4)
            return int(A[-1], 0) if take else p + 8
        if op == "jal":
            step(p + 4)
            t = int(d, 0)
            if t == 0x1B1F758:
                a = R["a0"]
                if producer:
                    helper(t, a)
                    assert (
                        get(a + 4, 2),
                        get(a + 6, 2),
                        get(a + 8, 4),
                        get(a + 12, 4),
                    ) == (n, m, p0, p1)
                else:
                    put(a + 4, 2, n)
                    put(a + 6, 2, m)
                    put(a + 8, 4, p0)
                    put(a + 12, 4, p1)
            elif t == 0x2DCE38:
                assert R["a1"] in (0x1B00AB0, 0x1B00A30) and R["a2"] == 0x1B00980
                for k in range(64):
                    put(R["a0"] + k, 1, k + (3 if R["a1"] == 0x1B00AB0 else 71))
            elif t == 0x2DD0B0:
                put(R["a0"], 16, get(R["a1"], 16))
            elif t == 0x2B7B20:
                request = R["a1"]
                assert get(request + 52, 4) == packet_cursor
                assert [get(get(request + off, 4), 1) for off in (32, 36, 40, 44, 48)] == [3, 3, 3, 3, 71]
                draws.append((R["a0"], request))
                R["v0"] = 0x123400
            else:
                raise ValueError(hex(t))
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
        elif op in ("lh", "lhu", "lw", "ld", "lq", "lwc1", "lqc2"):
            a = loc(b)
            if op == "lqc2":
                V[vr(d)] = [get(a + 4 * i, 4) for i in range(4)]
            elif op == "lwc1":
                F[d] = get(a, 4)
            else:
                R[d] = get(a, {"lh": 2, "lhu": 2, "lw": 4, "ld": 8, "lq": 16}[op])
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

    if producer:
        # Run retail reservation with the four samples used by update 1F340.
        put(source + 28, 4, 0x900000)
        put(source + 32, 2, 64)
        put(source + 34, 2, 16)
        for off in (36, 38, 40):
            put(source + off, 2, 0)
        request = 0x880000
        put(request, 4, source)
        put(request + 4, 2, 4)
        for _ in range((n + m + head) // 4):
            helper(0x1B1F680, request)
        assert get(source + 38, 2) == n + m and get(source + 40, 2) == head
        R.update(a0=node, a1=0)
    for i in range(45000):
        if not pc:
            break
        pc = step(pc)
    else:
        assert not draws
        return "loop"
    if not draws:
        return None
    assert len(draws) == 1
    assert get(0x1B00048, 4) == 0x123400
    end = get(root + 4, 4) + 16 + get(root + get(root + 4, 4) + 2, 2) * 24 + 2
    # The terminator writes only ptype. Check every later byte stays untouched.
    assert get(root + end - 2, 2) == 0xFF5A
    assert not any(root + end <= address < root + 0x4000 for address in M)
    header, request = draws[0]
    assert header == root
    norm = []
    for off in (0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68):
        v = get(request + off, 4)
        if off in (32, 36, 40, 44, 48):
            norm.append(tuple(get(v + i, 4) for i in range(0, 64, 4)))
        else:
            norm.append(v)
    return bytes(get(root + i, 1) for i in range(end)), norm


def draw_case(a, b, n, m, *args, **kwargs):
    results = [run(code, n, m, *args, **kwargs) for code in (a, b)]
    for result in results:
        assert isinstance(result, tuple) and len(result) == 2
        omd, draw = result
        assert isinstance(omd, bytes) and omd and draw
        group = int.from_bytes(omd[4:8], "little")
        count = n + m
        assert group == 32 + 3 * count * 16
        assert struct.unpack_from("<hhhh", omd, 16) == (1, 3 * count, 0, 0x44)
        assert struct.unpack_from("<bbh", omd, group) == (0, 4, 2 * (count - 1))
        for i in range(count - 1):
            for side in range(2):
                at = group + 16 + (2 * i + side) * 24
                first = 3 * i
                assert struct.unpack_from("<4H", omd, at + 16) == (
                    first, first + side + 1, first + 3, first + side + 4
                )
    assert results[0] == results[1]
    return results[0]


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


def main():
    data = (ROOT / "build/overlay-audit/overlay-group11-file09431.bin").read_bytes()

    def word(off):
        return struct.unpack_from("<I", data, off)[0]

    # Verify the sole direct caller and actual capacity/stride setup below.
    assert [
        word(i) for i in (0x1D5A0, 0x1D5A4, 0x1D5A8, 0x1D5C4, 0x1D5C8, 0x1D5CC, 0x1D5D0)
    ] == [
        0x26220040,
        0x24030040,
        0x24050010,
        0xAFA20018,
        0xA7A3001C,
        0xA7A5001E,
        0x0C6C7C9A,
    ]
    assert [word(i) for i in (0x1F424, 0x1F42C, 0x1F430)] == [
        0x24020004,
        0xA7A20124,
        0x0C6C7DA0,
    ]
    calls = [i for i in range(0, len(data) - 3, 4) if word(i) == 0x0C6C7DF6]
    assert len(calls) == 1 and word(calls[0] + 4) == 0x0000282D
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        obj, fixed, script, elf, blob, ret = [
            tmp / n
            for n in ("unit.o", "fixed.o", "unit.ld", "unit.elf", "unit.bin", "ret.bin")
        ]
        command(
            "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc",
            "-c",
            "-O2",
            "-G0",
            "-g0",
            "-Iinclude",
            HERE.parent / "ovl_09431_draw_trail_strip.c",
            "-o",
            obj,
        )
        command("mipsel-linux-gnu-objcopy", obj, fixed)
        names = [
            n for n in command("mipsel-linux-gnu-nm", "-u", fixed).split() if n != "U"
        ]
        addresses = {
            n: (0x2B7B20 if n == "op1_md_draw" else int(n.split("_")[1], 16))
            for n in names
        }
        script.write_text(
            "SECTIONS { . = 0x1b1f7d8; .text : { *(.text) } /DISCARD/ : { *(*) } }\n"
            + "\n".join(f"{n} = {addr:#x};" for n, addr in addresses.items())
        )
        command("mipsel-linux-gnu-ld", "-EL", "-T", script, fixed, "-o", elf)
        command("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
        ret.write_bytes(data[0x1F7D8:0x20034])
        a, b = [disassemble(f, 0x1B1F7D8) for f in (ret, blob)]
        ret.write_bytes(data[0x1F680:0x1F7D8])
        producer = disassemble(ret, 0x1B1F680)
    for n in (2, 3, 7):
        for m in (0, 1, 3):
            for opacity in (0.0, 0.5, 1.25):
                draw_case(a, b, n, m, opacity)
    for n, m in [(0, 0), (1, 0), (1, 1), (1, 5)]:
        assert (
            run(a, n, m, 1.0) == run(b, n, m, 1.0) == ("loop" if n + m >= 2 else None)
        )
    for count, head in [(4, 0), (60, 0)] + [(64, h) for h in range(0, 64, 4)]:
        n = min(count, 64 - head)
        draw_case(a, b, n, count - n, 1.0, head, producer)
    # The full, unwrapped ring has its final tangent in the adjoining node's
    # first quadword. Perturbing its Z must change the edge vertices alone.
    views = [
        draw_case(a, b, 64, 0, 1.0, 0, producer, adjacent_z=z)[0]
        for z in (-5.0, 9000.0)
    ]
    changed = {i for i, (l, r) in enumerate(zip(views[0], views[1])) if l != r}
    first_edge = 32 + (63 * 3 + 1) * 16
    assert changed and all(first_edge <= i < first_edge + 32 for i in changed)
    print(
        "45 baseline OMD/draw comparisons, two lookahead comparisons, two early exits and two bounded stalls passed"
    )


if __name__ == "__main__":
    main()
