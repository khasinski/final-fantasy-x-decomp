"""Run a single retail or compiled triangle with the same clip and winding flags."""
import itertools
import re
import struct


def prog(p):
    src = {}
    for a, o, s in re.findall('(?m)^\\s*([0-9a-f]+):\\s+[a-f0-9]{8}[ \\t]+(\\S+)[ \\t]*([^\\n]*)$', p):
        args = s.split(',') if s else []
        addr = re.fullmatch('(-?\\d+)\\((\\w+)\\)', args[-1]) if args else None
        if addr:
            args[-1:] = [addr[2], int(addr[1])]
        src[int(a, 16)] = (o, [int(x, 0) if isinstance(x, str) and re.fullmatch('-?(0x[0-9a-f]+|[0-9]+)', x) else x for x in args])
    return src


def fl(n):
    return struct.unpack('<f', struct.pack('<I', n & 0xffffffff))[0]


def fw(f):
    return int.from_bytes(struct.pack('<f', f), 'little')


def pack(v, n=32):
    return sum(((int(x) & (1 << n) - 1) << n * i for i, x in enumerate(v)))


def unpack(x, n=32):
    return [x >> i * n & (1 << n) - 1 for i in range(128 // n)]


def sg(x, n=32):
    return (x & (1 << n) - 1 ^ 1 << n - 1) - (1 << n - 1)


def face(code, variant, index, slot, alpha, flags, cross, clip1, clip2):
    trace = []
    regs = {}
    mem = {}
    V = [0] * 32
    status = iter((clip1, clip2))
    regs['zero'] = 0
    work, map_, entries, face_, proj, light, out, sp = (0x1000, 0x5000, 0x120000, 0x140000, 0x150000, 0x160000, 0x170000, 0x180000)

    def put(a, n, v):
        for i in range(n):
            mem[a + i] = v >> i * 8 & 255

    def get(a, n):
        return sum((mem.get(a + i, 165) << i * 8 for i in range(n)))

    def vf(*xs):
        return pack([fw(i) for i in xs])

    def vr(name):
        return int(re.search('vf(\\d+)', name)[1])
    compact = variant in ("compact retail", "compact C")
    stride = 16 if compact else 32
    for i, iv in enumerate((5, 1, 6)):
        put(face_ + i * 2, 2, iv)
        put(face_ + 20 + i * 2, 2, 7 - i)
        put(face_ + 8 + i * 4, 4, pack([-31 + i, 0x1234 - i], 16))
        put(proj + iv * stride, 16, vf(1.0 + i, -2.0 - i, i * 37.0, 0.125 * (i + 1)))
        if not compact:
            put(proj + iv * stride + 28, 4, 0xfa00 + iv)
        put(light + 16 * (7 - i), 16, vf(0.125 * (i + 1), 0.5 * (i + 1), 2 - i, -5))
    put(work + 0x420, 4, map_)
    put(work + 0x424, 4, index)
    put(work + 0x430, 4, entries)
    put(map_ + index * 2, 2, slot)
    put(entries + 96 * max(0, slot) + 94, 2, alpha)
    put(work + 0x2e0, 16, vf(128, 64, 200, 120))
    put(work + 0x350, 16, vf(0.25, 1.5, 0.75, 0.5))
    put(work + 0x370, 16, vf(-30, 20, 5, 1))
    put(work + 0x360, 16, pack([43, -34, 0, 0]))
    V[0] = vf(0, 0, 0, 1)
    V[19] = vf(0, 0, 0, 1)
    V[20] = vf(255, 255, 255, 255)
    regs.update(sp=sp, s4=work)
    xyz_mask = (1 << 96) - 1
    if variant == "compact C":
        regs.update(s1=face_, t4=proj, t3=light, t7=flags, a1=out, a2=out+128, t2=0, t5=1,
                    t1=0x1000, t6=0x28514a, a3=xyz_mask, s3=0xffffffff)
    elif variant in ("09044 C", "09065 C"):
        regs.update(s1=face_, t5=proj, t4=light, t8=flags, a1=out, t3=0, t6=1, a3=0x1000, t7=0x28514a)
    else:
        regs.update(t8=face_, s1=proj, s6=light, s2=flags, t7=out, t6=0, s3=1, t2=0xffffffff, t4=0x1000)
    if variant == "compact retail":
        regs["t3"] = xyz_mask
    # Start at the map lookup and stop after the final face of the batch.
    pc, stop, count_reg = {
        "09044 retail": (0x1b07910, 0x1b07ba8, "t6"),
        "09065 retail": (0x1b07d30, 0x1b07fc8, "t6"),
        "09044 C": (0x1b078ac, 0x1b07d0c, "t3"),
        "09065 C": (0x1b07ccc, 0x1b0812c, "t3"),
        "compact retail": (0x1b077a0, 0x1b07a14, "t6"),
        "compact C": (0x1b07754, 0x1b07bb4, "t2"),
    }[variant]

    def step(pc):
        op, A = code[pc]
        d = A[0] if A else None
        b = A[1] if len(A) > 1 else None
        c = A[2] if len(A) > 2 else None
        if op.startswith('v') or op == 'c2':
            trace.append((op, tuple(A)))
        elif op in ('cfc2', 'qmtc2', 'qmfc2'):
            trace.append((op, b))
        elif op in ('lqc2', 'sqc2'):
            trace.append((op, d, regs[b] + c))
        if op in ('beql', 'beqzl', 'beq', 'bnez', 'bnezl', 'beqz', 'bgez', 'bltz', 'blez', 'blezl', 'b'):
            taken = (op == 'b'

                     or (op in ('beq', 'beql') and sg(regs[d]) == sg(regs[b]))
                     or (op.startswith('bnez') and regs[d] != 0)
                     or (op in ('beqz', 'beqzl') and regs[d] == 0)
                     or (op == 'bgez' and sg(regs[d]) >= 0)
                     or (op == 'bltz' and sg(regs[d]) < 0)
                     or (op.startswith('blez') and sg(regs[d]) <= 0))
            if taken or not op.endswith('l'):
                step(pc + 4)
            return A[-1] if taken else pc + 8
        # Winding and clip outcomes are fixture inputs. Record their VU instructions
        # above so that path ordering and vertex operands must also agree.
        if op in ('nop', 'vnop', 'vopmula.xyz', 'vopmsub.xyz', 'c2'):
            pass
        elif op == 'cfc2':
            regs[d] = next(status)
        elif op == 'qmfc2':
            regs[d] = pack([0, 0, cross, 0]) if vr(b) == 9 else V[vr(b)]
        elif op == 'qmtc2':
            V[vr(b)] = regs[d]
        elif op in ('lw', 'lq', 'lh', 'lhu', 'lqc2'):
            n = {'lw': 4, 'lq': 16, 'lh': 2, 'lhu': 2, 'lqc2': 16}[op]
            v = get(regs[b] + c, n)
            if op == 'lqc2':
                V[vr(d)] = v
            else:
                regs[d] = sg(v, 16) if op == 'lh' else v
        elif op in ('sw', 'sq', 'sh', 'sqc2'):
            put(regs[b] + c, {'sw': 4, 'sq': 16, 'sh': 2, 'sqc2': 16}[op], V[vr(d)] if op == 'sqc2' else regs[d])
        elif op == 'li':
            regs[d] = b
        elif op == 'lui':
            regs[d] = b << 16
        elif op == 'ori':
            regs[d] = regs[b] | c
        elif op in ('add', 'addu', 'addi', 'addiu'):
            regs[d] = regs[b] + (regs[c] if isinstance(c, str) else c) & 0xffffffff
        elif op == 'mult':
            regs[d] = regs[b] * regs[c] & 0xffffffff
        elif op in ('sll', 'dsll'):
            regs[d] = regs[b] << c
        elif op in ('and', 'andi', 'pand'):
            regs[d] = regs[b] & (regs[c] if isinstance(c, str) else c)
        elif op == 'pexth' or op == 'pextlh':
            regs[d] = pack(unpack(regs[c], 16)[:4])
        elif op == 'pextuw':
            regs[d] = regs[c] >> 64 & 0xffffffff
        elif op == 'psllw':
            regs[d] = pack([x << c for x in unpack(regs[b])])
        elif op == 'psraw':
            regs[d] = pack([sg(x) >> c for x in unpack(regs[b])])
        elif op == 'pcpyld':
            regs[d] = regs[c] & 0xffffffffffffffff | (regs[b] & 0xffffffffffffffff) << 64
        elif op == 'paddw':
            regs[d] = pack([x + y for x, y in zip(unpack(regs[b]), unpack(regs[c]))])
        elif op == 'move':
            regs[d] = regs[b]
        elif op == 'or':
            regs[d] = regs[b] | regs[c]
        elif op.startswith('v'):
            name, mask = op.split('.')
            di = vr(d)
            old = unpack(V[di])
            x = unpack(V[vr(b)])
            y = unpack(V[vr(c)]) if c else x
            for lane, letter in enumerate('xyzw'):
                if letter not in mask:
                    continue
                ix, iy = (x[lane], y[lane])
                fx, fy = (fl(ix), fl(iy))
                if name == 'vmr32':
                    v = x[(lane + 1) % 4]
                elif name == 'vmove':
                    v = ix
                elif name.startswith('vitof'):
                    v = fw(sg(ix) / 2 ** int(name[5:]))
                elif name.startswith('vftoi'):
                    v = int(fx * 2 ** int(name[5:]))
                elif name in ('vmul', 'vmulw', 'vsub', 'vadd', 'vmax', 'vmini'):
                    v = fw({'vmul': lambda: fx * fy, 'vmulw': lambda: fx * fl(y[3]), 'vsub': lambda: fx - fy, 'vadd': lambda: fx + fy, 'vmax': lambda: max(fx, fy), 'vmini': lambda: min(fx, fy)}[name]())
                else:
                    raise ValueError(op)
                old[lane] = v
            V[di] = pack(old)
        else:
            raise ValueError(hex(pc), op, A)
        return pc + 4
    for i in range(500):
        if pc == stop:
            break
        pc = step(pc)
    else:
        raise AssertionError('budget')
    return (get(work + 0x424, 4), get(work + 0x434, 4), regs[count_reg], bytes((get(out + i, 1) for i in range(144))), trace)


def verify_paths(programs):
    cases = itertools.product(
        [0, 0xffff, 0x10004], [-9, -2, -1, 0, 3], [0, 128, 2048, 3968, 4096, 65535],
        [0, 16], [-1, 0, 1], [(0, 0), (2, 0), (0, 16)],
    )
    for i, args in enumerate(cases):
        index, slot, alpha, flags, cross, (clip1, clip2) = args
        results = {
            variant: face(code, variant, index, slot, alpha, flags, cross, clip1, clip2)
            for variant, code in programs
        }
        for cid in ("09044", "09065", "compact"):
            assert results[cid + " retail"] == results[cid + " C"], (cid, args)
        assert results["09044 retail"] == results["09065 retail"], args
        counter, current, accepted, pkt, trace = results["09065 retail"]
        compact = results["compact retail"]
        assert compact[:3] == (counter, current, accepted)
        if accepted:
            expected = bytearray(pkt)
            for offset in (44, 92, 140):
                expected[offset:offset+4] = bytes(4)
            assert compact[3] == expected, args
        else:
            assert compact[3] == pkt, args
        assert counter == ((index & ~0xffff) | ((index + 1) & 0xffff))
        assert current == (0x120000 + 96 * slot if slot >= 0 else 0xa5a5a5a5)
        assert accepted == (slot != -2 and (not (slot < 0 and flags and (cross <= 0))) and (not clip1) and (not clip2))
        if accepted:
            k = min(255, max(1, int(120 * (alpha / 4096.0 if slot >= 0 else 0.5) + 1)))
            assert all((int.from_bytes(pkt[n:n + 4], 'little') == k for n in (28, 76, 124)))
    print(i + 1, 'cases agree across fog and compact packet paths, including XYZ, fog, slot alpha and cursor wrap')
