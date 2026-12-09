"""Link 09208:DFA0 and trace its scene initialization and state transitions offline."""
from pathlib import Path
import re
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[4]
BASE = 0x01B00000
ENTRY = BASE + 0xDFA0


def run(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def rebuild(tmp, source=ROOT / "overlays/wip/09208/ovl_09208_dfa0.c", entry=ENTRY):
    unit, fixed, ld, elf, blob = [tmp / n for n in ("unit.o", "fixed.o", "unit.ld", "unit.elf", "text.bin")]
    run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-O2", "-G0", "-g0",
        "-Iinclude", "-Ioverlays", "-c", source, "-o", unit)
    run("mipsel-linux-gnu-objcopy", unit, fixed)
    symbols = dict(re.findall(r"^(\w+)\s*=\s*(0x[0-9a-fA-F]+);", (ROOT / "config/symbol_addrs.txt").read_text(), re.M))
    resolvers = []
    for line in run("mipsel-linux-gnu-nm", "-u", fixed).splitlines():
        name = line.split()[-1]
        address = "0x" + name.split("_")[1] if re.fullmatch(r"(D|func)_[0-9A-F]{8}", name) else symbols[name]
        resolvers.append(f"{name} = {address};")
    ld.write_text(f"SECTIONS {{ . = {entry:#x}; .text : {{ *(.text) }} .rodata : {{ *(.rodata*) }} /DISCARD/ : {{ *(*) }} }}\n"
                  + "\n".join(resolvers))
    run("mipsel-linux-gnu-ld", "-EL", "-T", ld, fixed, "-o", elf)
    run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
    code_size = len(blob.read_bytes())
    run("mipsel-linux-gnu-objcopy", "-O","binary","-j",".text","-j",".rodata",elf,blob)
    return blob.read_bytes(), code_size



U32 = 0xffffffff
ARG, OBJ, SP = (0x850000, 0x851000, 0x860000)
SIGNALS = (0xb9f0, 0xba28, 0xbc20, 0xbc68)
WIDTH = {0x13d38: 4, 0x16ad8: 2, 0x16c08: 3, 0xfed8: 3, 0x1a868: 5, 0x17c60: 3, 0x11d20: 4, 0x11a10: 7, 0xfcc8: 3, 0x1b718: 6, 0x1b6e0: 2, 0x17790: 2, 0x13830: 3, 0x18fb0: 6, 0x1bf88: 6, 0x13ee0: 1, 0x13dd8: 1, 0x1cfe0: 1}
# Setup messages are recorded as words. Teardown callbacks take one object pointer.
WIDTH.update({0x126b0: 2, 0x11f68: 4, 0x128a8: 3, 0x128f8: 3, 0x12628: 4, 0x16ce8: 4})
WIDTH.update(dict.fromkeys((0x125c0, 0x11ff0, 0x1c0e0, 0x1bfd8, 0xfe70, 0xfd48,
                            0x11cb8, 0x11ad0, 0x11ee0, 0x11d90), 1))



def bits(f):
    return int.from_bytes(struct.pack('<f', f), 'little')


def fl(v):
    return struct.unpack('<f', v.to_bytes(4, 'little'))[0]


def trace(data, size, state, timer, summon=255, scene=0, *, entry=ENTRY,
          signals=SIGNALS, widths=WIDTH, total=U32, observed_words=()):
    mem = {}
    r = [0] * 32
    f = [0] * 32
    r[4] = ARG
    r[29] = SP
    events = []
    fp_condition = False

    def store(addr, n, x):
        for i in range(n):
            mem[addr + i] = x >> 8 * i & 255

    def load(addr, n):
        return sum((mem.get(addr + i, data[addr + i - BASE] if BASE <= addr + i < BASE + len(data) else 0) << 8 * i for i in range(n)))

    def vec(addr):
        return tuple((load(addr + i, 4) for i in (0, 4, 8, 12)))

    def setvec(addr, vals):
        for i, v in enumerate(vals):
            store(addr + 4 * i, 4, v)
    for addr, val in [(ARG, 0x852000), (ARG + 4, OBJ), (OBJ + 24, state), (OBJ + 40, total), (OBJ + 44, timer), (BASE + 0x904, 261), (BASE + 0x910, 7), (BASE + 0x848, 0x880000), (BASE + 0x1e36c, 0x880800), (BASE + 0x854, 17), (BASE + 0x850, 23)]:
        store(addr, 4, val)
    for i, offset in enumerate(signals):
        store(BASE + offset, 4, i + 400)
    setvec(BASE + 0x88f0, map(bits, (4, 8, 12, 16)))

    def callback(fn):
        rel = fn - BASE
        args = tuple(r[4:10])
        a, b, c = args[:3]
        result = 0x900000
        if rel in widths:
            payload = tuple((load(a + i * 4, 4) for i in range(widths[rel])))
            if rel == 0x13d38:
                payload = (*payload[:3], load(a + 12, 1))
            events.append((fn, payload))
        elif rel == 0xcd88:
            events.append((fn, args))
        elif fn == 0x1ce2f0:
            events.append((fn, (a, b)))
        elif fn == 0x1ce940:
            events.append((fn, (a,)))
            result = summon
        elif fn == 0x1af358:
            events.append((fn, ()))
            result = scene
        elif fn == 0x1b6790:
            setvec(b, map(bits, (-4, 6, 9, 1)))
            events.append((fn, (a, b)))
        elif fn == 0x2dd0b0:
            setvec(a, vec(b))
            events.append((fn, (a, b)))
        elif fn == 0x2dd020:
            left, right = (vec(b), vec(c))
            setvec(a, [bits(fl(x) + fl(y)) for x, y in zip(left, right)])
            events.append((fn, (left, right, vec(a))))
        elif fn == 0x1b6bb0:
            events.append((fn, (a, vec(b))))
        elif fn in (0x282060, 0x2b49a0, 0x14d3f0, 0x1c5e90):
            events.append((fn, args[:3]))
        else:
            raise ValueError('unmodelled callback', hex(fn))
        r[2] = result

    def signed(x):
        return (x ^ 0x80000000) - 0x80000000

    def step(p):
        nonlocal fp_condition
        assert entry <= p < entry + size, hex(p)
        w = load(p, 4)
        op = w >> 26
        rs = w >> 21 & 31
        rt = w >> 16 & 31
        rd = w >> 11 & 31
        im = (w & 65535) - ((w >> 15 & 1) << 16)
        a = r[rs]
        b = r[rt]
        address = a + im & U32
        if op in (2, 3):
            step(p + 4)
            dest = (w & 0x3ffffff) * 4
            if op == 3:
                callback(dest)
                return p + 8
            return dest
        if op in (4, 5, 6, 7, 20, 21, 22, 23):
            take = {4: a == b, 5: a != b, 6: signed(a) <= 0, 7: signed(a) > 0}[op % 16]
            if take or op < 20:
                step(p + 4)
            return p + 4 + 4 * im if take else p + 8
        if op == 0:
            fn = w & 63
            if fn == 8:
                step(p + 4)
                return a
            if fn == 0:
                r[rd] = b << (w >> 6 & 31) & U32
            elif fn in (33, 45):
                r[rd] = a + b & U32
            elif fn == 37:
                r[rd] = a | b
            else:
                raise ValueError(hex(p), hex(w))
        elif op == 15:
            r[rt] = im << 16 & U32
        elif op in (8, 9):
            r[rt] = address
        elif op in (10, 11):
            r[rt] = int((signed(a) if op == 10 else a) < im)
        elif op == 12:
            r[rt] = a & (w & 65535)
        elif op == 13:
            r[rt] = a | w & 65535
        elif op in (35, 36, 37, 55):
            r[rt] = load(address, {35: 4, 36: 1, 37: 2, 55: 8}[op])
        elif op in (40, 41, 43, 63, 31):
            store(address, {40: 1, 41: 2, 43: 4, 63: 8, 31: 16}[op], b)
        elif op == 49:
            f[rt] = load(address, 4)
        elif op == 57:
            store(address, 4, f[rt])
        elif op == 17 and rs == 8 and rt in (0, 1, 2, 3):
            take = fp_condition == bool(rt & 1)
            if take or not (rt & 2):
                step(p + 4)
            return p + 4 + 4 * im if take else p + 8
        elif op == 17 and rs == 16 and (w & 63) == 52:
            fp_condition = fl(f[rd]) < fl(f[rt])
        elif op == 17 and rs == 16 and (w & 63) == 1:
            f[w >> 6 & 31] = bits(fl(f[rd]) - fl(f[rt]))
        elif op == 17 and rs == 4:
            f[rd] = b
        elif op == 17 and rs == 16 and (w & 63 == 0):
            f[w >> 6 & 31] = bits(fl(f[rd]) + fl(f[rt]))
        else:
            raise ValueError(hex(p), hex(w))
        r[0] = 0
        return p + 4
    pc = entry
    for i in range(1200):
        if not pc:
            break
        pc = step(pc)
    else:
        raise ValueError('instruction budget')
    return (events, tuple((load(OBJ + n, 4) for n in (24, 40, 44))), tuple((load(BASE + n, 4) for n in signals)), vec(OBJ + 48), vec(OBJ + 64), vec(BASE + 0x88f0)) + tuple(load(address, 4) for address in observed_words)


def verify_owners(raw):
    # The scene and its companions have distinct callback objects. The
    # constructors install callbacks and use object+0x18 as the state.
    expected = {
        0xF9FC: 0x2484BC90, 0xF864: 0x2442DFA0, 0xF89C: 0xAE000018,
        0xFA08: 0x2484BC50, 0xDF4C: 0x2442CE38, 0xDF8C: 0xAE020018,
        0xD07C: 0x2484B9D8, 0xC71C: 0x2442C458, 0xC75C: 0xAE11001C, 0xC760: 0xAE000018,
        0xE610: 0x2484BC08, 0xCD94: 0x2442CBA8, 0xCE08: 0xAE000018,
    }
    for offset, word in expected.items():
        assert struct.unpack_from('<I', raw, offset)[0] == word, hex(offset)


def main():
    raw = (ROOT / 'build/overlay-audit/overlay-group11-file09208.bin').read_bytes()
    verify_owners(raw)
    with tempfile.TemporaryDirectory() as name:
        image, size = rebuild(Path(name))
    compiled = bytearray(raw)
    compiled[ENTRY-BASE:ENTRY-BASE+len(image)] = image

    def compare(state, timer, summon=255, scene=0):
        args = state, timer, summon, scene
        original = trace(raw, 6328, *args)
        assert trace(compiled, size, *args) == original, args
        return original

    for summon in (255, 9):
        for scene in (0, 0x1590000):
            events, counters, signals, position, saved, modified = compare(0, 0, summon, scene)
            calls = [args for fn, args in events if fn == 0x1CE940]
            assert calls == [(0x105,)] * (1 if summon == 255 else 2)
            character = next(args for fn, args in events if fn == BASE + 0x13D38)
            assert character == (BASE+0x8e00, BASE+0xcf0, 1 if summon == 255 else summon, 0)
            assert counters == (10, 0, 1) and signals == (10, 401, 402, 403)
            assert tuple(map(fl, position)) == (-4, 6, 9, 1)
            assert tuple(map(fl, saved)) == (4, 8, 12, 16)
            assert tuple(map(fl, modified)) == (4, 8, 92 if scene else 12, 16)

    # States 12 and 13 pair different bone and particle instances with program 8.
    # State 13 additionally redispatches through 20, resetting the clock in this update.
    for state, threshold, bone, target, slot in ((12, 53, 17, 6, 4), (13, 54, 23, 5, 3)):
        for timer in (threshold-1, threshold, threshold+1):
            events, counters, *_ = compare(state, timer)
            if timer < threshold:
                assert not events and counters == (state, 0, timer+1)
                continue
            args = dict(events)
            assert args[BASE+0x13830] == (BASE+0x8ea0, bone, BASE+0x9080+48*target+32)
            assert args[BASE+0x1bf88] == (BASE+0xaac0+256*slot, BASE+0xd30, BASE+0x95c0+0x150*slot,
                                         0x880800, BASE+0x1e340, 8)
            assert counters == ((13, 0, timer+1) if state == 12 else (21, 0, 1))
    for state, threshold in ((21,15), (31,5), (41,30), (42,50), (43,70), (73,50)):
        for timer in (threshold-1, threshold, threshold+1):
            compare(state, timer)
    assert compare(10000, 0)[2] == (10000,)*4
    assert compare(555, -1)[1] == (555, 0, 0)
    # Exercise every explicit switch case, including the late fade and teardown calls.
    states = (0, 10, 11, 12, 13, 20, 21, 22, 23, 24, 30, 31, 32, 33,
              40, 41, 42, 43, 44, 50, 51, 52, 53, 60, 61, 62, 63, 64,
              70, 71, 72, 73, 10000)
    for state in states:
        for timer in (0, 1, 7, 30, 53, 54, 60, 90, 120, 255, 10000):
            compare(state, timer)

    # State 52 subtracts one step only when the particle scale exceeds 0.03f.
    address = BASE + 0x913c
    for initial in (bits(0.03) - 1, bits(0.03), bits(0.03) + 1):
        outcomes = []
        for blob, length in ((raw, 6328), (compiled, size)):
            data = bytearray(blob)
            struct.pack_into('<I', data, address - BASE, initial)
            outcomes.append(trace(data, length, 52, 0, observed_words=(address,)))
        assert outcomes[0] == outcomes[1]
        expected = bits(fl(initial) - fl(bits(0.001))) if initial > bits(0.03) else initial
        assert outcomes[0][-1] == expected
    print("Retail dispatch, callback arguments, scene vectors and the scale threshold matched")



if __name__ == '__main__':
    main()
