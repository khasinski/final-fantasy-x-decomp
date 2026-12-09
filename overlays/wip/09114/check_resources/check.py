"""Trace the six resource-node states from the real controller entry in ffx-decomp."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import struct
import tempfile

# Both focused fixtures link the same controller with retail symbol addresses.
spec = spec_from_file_location("d258_build", Path(__file__).resolve().parents[1] / "check_cleanup/check.py")
build = module_from_spec(spec)
spec.loader.exec_module(build)
BASE, ENTRY, ROOT, rebuild = build.BASE, build.ENTRY, build.ROOT, build.rebuild

def trace_state(blob, state, timer, code_size, ready=True, message_sizes=None,
                initial_words=None, observed_words=()):
    sp = 0x800000
    obj = 0x810000
    arg = 0x820000
    reg = [0] * 32
    fp = [0] * 32
    reg[4] = arg
    reg[29] = sp
    mem = {BASE + 68: 4, arg + 4: obj, obj + 24: state, obj + 48: timer & 0xffffffff, obj + 44: 0xffffffff, BASE + 2400: 0x830000}
    mem.update({BASE + 0x1eb7c: 0x850000, BASE + 0x4694: 0x3f800000,
                BASE + 0x5360 + 0x144: BASE + 0x4f40})
    if initial_words is not None:
        mem.update(initial_words)
    if message_sizes is None:
        message_sizes = {BASE + 0x1bf20: 6, BASE + 0x1bee8: 2}
    condition = False
    calls = []
    ev = []
    pc = ENTRY

    def get(a):
        if a in mem:
            return mem[a]
        if BASE <= a < BASE + len(blob) and a % 4 == 0:
            return struct.unpack_from('<I', blob, a - BASE)[0]
        return 0

    def signed(x):
        return (x ^ 0x80000000) - 0x80000000

    def step(p):
        assert ENTRY <= p < ENTRY + code_size, hex(p)
        nonlocal condition
        w = get(p)
        op = w >> 26
        s = w >> 21 & 31
        t = w >> 16 & 31
        rd = w >> 11 & 31
        im = (w & 65535) - ((w >> 15 & 1) << 16)
        a = reg[s]
        b = reg[t]
        addr = a + im & 0xffffffff
        if op == 3:
            step(p + 4)
            fn = (w & 0x3ffffff) * 4
            calls.append(fn)
            if fn in message_sizes:
                n = message_sizes[fn]
                ev.append((fn, reg[4] - reg[29], tuple((get(reg[4] + 4 * i) for i in range(n)))))
            reg[2] = (0 if ready else 1) if fn == 0x2d0570 else (0x900000 if ready else 0)
            return p + 8
        if op == 1 and t == 3:
            if signed(a)>=0:
                step(p+4)
                return p+4+4*im
            return p+8
        if op in (4, 5, 6, 7, 20, 21, 22, 23):
            take = {4: a == b, 5: a != b, 6: signed(a) <= 0, 7: signed(a) > 0}[op - 16 if op >= 20 else op]
            if take or op < 20:
                step(p + 4)
            return p + 4 + 4 * im if take else p + 8
        if op == 0:
            f = w & 63
            if f == 8:
                step(p + 4)
                return a
            if f == 0:
                reg[rd] = b << (w >> 6 & 31) & 0xffffffff
            elif f == 37:
                reg[rd] = a | b
            elif f in (33, 45):
                reg[rd] = a + b & 0xffffffff
            else:
                raise ValueError(hex(p), hex(w))
        elif op == 15:
            reg[t] = im << 16 & 0xffffffff
        elif op in (8, 9):
            reg[t] = addr
        elif op in (10, 11):
            reg[t] = int((signed(a) if op == 10 else a) < im)
        elif op == 12:
            reg[t] = a & (w&65535)
        elif op == 13:
            reg[t] = a | w & 65535
        elif op in (35, 36, 37, 55):
            reg[t] = get(addr)
        elif op in (40, 41, 43, 63):
            mem[addr] = b
        elif op == 49:
            fp[t] = get(addr)
        elif op == 57:
            mem[addr] = fp[t]
        elif op == 17:
            if s == 8:
                take = bool(t & 1) == condition
                if take or not (t & 2):
                    step(p+4)
                return p+4+4*im if take else p+8
            if s == 16 and (w & 63) >= 48:
                left,right=[struct.unpack('<f',struct.pack('<I',z))[0] for z in (fp[rd],fp[t])]
                condition=(left<right and bool(w&4)) or (left==right and bool(w&2))
            elif s == 4:
                fp[rd] = b
            elif s == 16 and w & 63 in (0, 1, 2, 6):
                fl = lambda v: struct.unpack('<f', struct.pack('<I', v))[0]
                v = fl(fp[rd])
                u = fl(fp[t])
                operation = w & 63
                if operation == 0:
                    v += u
                elif operation == 1:
                    v -= u
                elif operation == 2:
                    v *= u
                fp[w >> 6 & 31] = struct.unpack('<I', struct.pack('<f', v))[0]
            else:
                raise ValueError(hex(p), hex(w))
        else:
            raise ValueError(hex(p), hex(w))
        reg[0] = 0
        return p + 4
    for i in range(600):
        if pc == 0:
            break
        pc = step(pc)
    else:
        raise AssertionError('budget')
    return (ev, calls, get(obj + 24), get(obj + 48), get(obj + 44),
            get(BASE + 0xab50 + 44), tuple(get(address) for address in observed_words))



def check_constructor(data):
    """Follow the wrapper to the bank-6 lookup and check the initialized fields."""
    def word(offset):
        return struct.unpack_from('<I', data, offset)[0]

    def jal(address):
        return 0x0C000000 | (address >> 2)

    assert jal(BASE + 0x1C140) in [word(pc) for pc in range(0x1BF20, 0x1BF6C, 4)]
    for offset, instruction in {
        0x1C16C: 0x8E040010,  # resource = message+0x10
        0x1C170: 0x24050006,  # bank 6
        0x1C174: 0x8E060014,  # index = message+0x14
        0x1C178: jal(0x002B49A0),
        0x1C184: 0xAC620024,  # lookup result -> entry
        0x1C18C: 0x8E030008, 0x1C190: 0xAC43001C,  # source -> object+0x1c
        0x1C198: 0x8E03000C, 0x1C19C: 0xAC430020,  # target -> object+0x20
        0x1C1A4: 0x24030040, 0x1C1A8: 0xAC430034,  # value34 = 64
        0x1C1B0: 0x24030100, 0x1C1B4: 0xAC430028,  # value28 = 256
        0x1C1BC: 0xAC40002C,  # flags = 0
    }.items():
        assert word(offset) == instruction, hex(offset)


if __name__ == '__main__':
    orig = (ROOT / 'build/overlay-audit/overlay-group11-file09114.bin').read_bytes()
    check_constructor(orig)
    with tempfile.TemporaryDirectory() as name:
        linked = rebuild(Path(name))
    ours = bytearray(orig)
    ours[ENTRY - BASE:ENTRY - BASE + len(linked)] = linked
    for st, index, threshold, newstate in [(0, 0, 0, 11), (30, 1, 80, 31), (70, 2, 40, 71), (102, 3, 12, 103), (93, 5, 53, 94), (94, 4, 60, 95)]:
        for timer in [-1, 0, threshold - 1, threshold, threshold + 1, 0x7fffffff]:
            a = trace_state(orig, st, timer, 8224)
            b = trace_state(ours, st, timer, len(linked))
            assert a == b, (st, timer, a, b)
            eligible = st == 0 or timer >= threshold
            assert a[2] == (newstate if eligible else st)
            if eligible:
                init, start = a[0]
                source = (0xd30, 0x5360, 0xd30, 0xd30, 0x5210, 0x5210)[index]
                target = (0xca0, 0xca0, 0x4c80, 0x4c80, 0xca0, 0xca0)[index]
                assert init[2] == (BASE + 0xab50 + 56 * index, BASE + 0xf70, BASE + source, BASE + target, 0x830000, index)
                assert start[2] == (init[2][0], 0)
            else:
                assert not a[0]
    print('36 stage/frame combinations: all calls, resource object/parent/source/target/bank/index, flags, state and both counters agree')
