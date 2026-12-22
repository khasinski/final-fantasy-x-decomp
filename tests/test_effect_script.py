"""tools/effect_script.py: the text format, and the original scripts and interpreters.

The Original* tests need build/overlay-audit and are skipped without it.
"""
import itertools
import re
import struct
import sys
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
import effect_script  # noqa: E402
from effect_script import BASE, LENGTHS, NAMES, OPS, EffectScriptError  # noqa: E402

M32 = 0xFFFFFFFF


def image(blocks, size=0x1000):
    data = bytearray(size)
    for addr, code in blocks:
        data[addr - BASE:addr - BASE + len(code)] = code
    return bytes(data)


CONTROL = """
.org 0x01b00100
    LOOP 3
        WAIT 2
        CALL inner
    LOOP_END
    SET_REG 3, 0x01b00190
    SET_REG_HERE 1        ; passed twice, the second time through register 1
    GOTO_IF_NATIVE 0x01b00800, done
    GOTO_REG 3
done:
    STOP
.org 0x01b00180
    GOTO done
.org 0x01b00190
    SET_REG 3, 0x01b00180
    GOTO_REG 1
.org 0x01b00200
inner:
    LOOP 2
    WAIT 1
    LOOP_END
    RETURN
"""


class FormatTests(unittest.TestCase):
    def test_every_opcode_round_trips(self):
        for op, (name, head, kinds) in enumerate(OPS):
            for fill in (0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0x12345678):
                # An unused argument must survive as well.
                for arg in (0, 1, 0x7FFF, 0x8000, 0xFFFF):
                    raw = struct.pack(f"<{LENGTHS[op]}I", op | arg << 16, *[fill] * len(kinds))
                    text = f".org 0x01b00100\n{effect_script.format_instruction(op, arg, [fill] * len(kinds))}\n"
                    self.assertEqual(effect_script.assemble(text), [(0x01B00100, raw)], text)

    def test_labels_and_blocks(self):
        data = image(effect_script.assemble(CONTROL))
        text = effect_script.disassemble(data, [0x01B00100])
        self.assertIn("L_01B00200:", text)
        self.assertEqual(effect_script.assemble(text), effect_script.assemble(CONTROL))

    def test_rejects_bad_source(self):
        for line in ("NOPE", "WAIT", "WAIT 65536", "WAIT -1", "WAIT 1, 2", "GOTO nowhere",
                     "TARGET_ALPHA 0, 0.0001, 0", "TARGET_ALPHA 0, 524288.0, 0", "TARGET_ALPHA 0, nan, 0",
                     "TARGET_VISIBLE 32768, 0", "TEX_CUE 0x01b00000, 1", "a:\na:", ".org 0x01b00102",
                     ".org 0x01b00100\nWAIT 1"):
            with self.subTest(line), self.assertRaises(EffectScriptError):
                effect_script.assemble(".org 0x01b00100\nSTOP\n" + line)
        with self.assertRaises(EffectScriptError):
            effect_script.assemble("STOP")

    def test_rejects_bad_images(self):
        for raw in ((53,), (0, 0xFFFF)):  # an invalid opcode, also after a valid one
            with self.assertRaises(EffectScriptError):
                effect_script.walk(image([(BASE, struct.pack(f"<{len(raw)}I", *raw))]), [BASE])
        with self.assertRaises(EffectScriptError):  # operand past the end
            effect_script.walk(struct.pack("<I", NAMES["GOTO"]), [BASE])
        # A jump into the operand of another instruction.
        overlap = image([(BASE, struct.pack("<4I", NAMES["GOTO_IF_NATIVE"], NAMES["STOP"], BASE + 4, NAMES["STOP"]))])
        with self.assertRaises(EffectScriptError):
            effect_script.walk(overlap, [BASE])

    def test_lengths_and_names_match_the_header(self):
        self.assertEqual(len(OPS), 53)
        self.assertEqual(len(NAMES), 53)
        self.assertEqual(LENGTHS, [
            1, 2, 1, 1, 1, 2, 1, 2, 2, 2, 2, 1, 1, 3, 3, 3, 1, 3, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 5, 5,
            4, 4, 5, 3, 2, 3, 3, 1, 1, 2, 4, 1, 2, 1, 1, 2, 6, 6, 2, 3, 3, 2, 1])


class TraceTests(unittest.TestCase):
    def steps(self, frames=None, native=lambda a: 0):
        data = image(effect_script.assemble(CONTROL))
        return [(t, OPS[op][0]) for t, _, op, _, _ in effect_script.trace(data, 0x01B00100, frames, native)]

    def test_control_flow(self):
        steps = self.steps()
        self.assertEqual(steps[-1], (12, "STOP"))  # 3 * (2 + 2 * 1)
        self.assertEqual(steps.count((12, "GOTO_REG")), 3)
        self.assertNotIn("GOTO_REG", [n for _, n in self.steps(native=lambda a: 1)])

    def test_gated_variant_skips_zero_frame_ticks(self):
        self.assertEqual(self.steps(itertools.repeat(1)), self.steps())
        self.assertEqual(self.steps(itertools.repeat(2)), self.steps())
        self.assertEqual(self.steps(itertools.cycle((0, 1)))[-1], (25, "STOP"))

    def test_waits_without_an_end(self):
        for count in ("0", "FOREVER"):
            data = image(effect_script.assemble(f".org 0x01b00000\nWAIT {count}\nSTOP"))
            self.assertEqual(len(list(effect_script.trace(data, BASE))), 1)


class Ee:
    """Just enough MIPS to run the interpreter loop and opcodes 0..12 and 49."""
    VM, STACK, RETURN = 0x01F00000, 0x01F08000, 0xDEAD0000

    def __init__(self, vm, script, gate, native, data=None):
        self.vm = vm
        self.ram = bytearray(0x10000)
        self.image = data or vm["data"]
        self.gate, self.native = gate, native
        self.steps, self.tick = [], 0
        self.code = {vm["handlers"][i]: i for i in range(len(OPS))}
        self.pure = {*range(13), NAMES["GOTO_IF_NATIVE"]}
        self.call(vm["start"], self.VM, script)

    def mem(self, addr):
        if addr >= self.VM:
            return self.ram, addr - self.VM
        return self.image, addr - BASE

    def load(self, addr, fmt):
        buf, off = self.mem(addr)
        return struct.unpack_from(fmt, buf, off)[0]

    def store(self, addr, fmt, value):
        buf, off = self.mem(addr)
        struct.pack_into(fmt, buf, off, value & (1 << 8 * struct.calcsize(fmt)) - 1)

    def call(self, pc, a0, a1=0):
        r = self.r = [0] * 32
        r[4], r[5], r[29], r[31] = a0, a1, self.STACK, self.RETURN
        after = pc + 4
        for _ in range(200000):
            if pc == self.RETURN:
                return r[2]
            op = self.code.get(pc)
            inside = self.vm["start"] <= pc < self.vm["step"] + 0x110 or self.vm["handlers"][0] <= pc < self.vm["start"]
            if op is not None:
                self.steps.append((self.tick, r[5], op))
            if not inside or op is not None and op not in self.pure:
                r[2] = r[5] + 4 * LENGTHS[op] if op is not None else self.outside(pc)
                pc, after = r[31], r[31] + 4
                continue
            pc, after = after, self.execute(self.load(pc, "<I"), pc, after)
            if after is None:  # branch likely, not taken
                pc, after = pc + 4, pc + 8
        raise AssertionError("runaway")

    def outside(self, pc):
        return next(self.gate) if pc == 0x00116068 else self.native(pc)

    def execute(self, w, at, delay):
        r = self.r
        op, rs, rt, rd, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w & 63
        imm = effect_script.signed(w & 0xFFFF, 16)
        s32 = lambda v: effect_script.signed(v & M32, 32)
        nxt, dest, value = delay + 4, 0, 0
        branch = at + 4 + imm * 4
        if op == 0 and fn in (8, 9):
            nxt = r[rs]
            dest, value = (rd, at + 8) if fn == 9 else (0, 0)
        elif op == 0:
            dest = rd
            value = {0: lambda: s32(r[rt] << (w >> 6 & 31)), 2: lambda: s32((r[rt] & M32) >> (w >> 6 & 31)),
                     0x0A: lambda: r[rs] if not r[rt] else r[rd], 0x0B: lambda: r[rs] if r[rt] else r[rd],
                     0x21: lambda: s32(r[rs] + r[rt]), 0x23: lambda: s32(r[rs] - r[rt]), 0x24: lambda: r[rs] & r[rt],
                     0x25: lambda: r[rs] | r[rt], 0x26: lambda: r[rs] ^ r[rt], 0x2A: lambda: int(r[rs] < r[rt]),
                     0x2B: lambda: int(r[rs] % 2**64 < r[rt] % 2**64), 0x2D: lambda: r[rs] + r[rt]}[fn]()
        elif op in (2, 3):
            nxt = (w & 0x3FFFFFF) << 2
            dest, value = (31, at + 8) if op == 3 else (0, 0)
        elif op in (4, 5, 20, 21):
            if (r[rs] == r[rt]) == (op in (4, 20)):
                nxt = branch
            elif op >= 20:
                return None
        elif op in (9, 10, 11, 12, 13, 14, 15):
            dest = rt
            value = {9: s32(r[rs] + imm), 10: int(r[rs] < imm), 11: int(r[rs] % 2**64 < imm % 2**64),
                     12: r[rs] & w & 0xFFFF, 13: r[rs] | w & 0xFFFF, 14: r[rs] ^ w & 0xFFFF, 15: s32(w << 16)}[op]
        elif op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x37):
            dest = rt
            value = self.load(r[rs] + imm & M32, {0x20: "<b", 0x21: "<h", 0x23: "<i", 0x24: "<B", 0x25: "<H", 0x37: "<q"}[op])
        elif op in (0x28, 0x29, 0x2B, 0x3F):
            self.store(r[rs] + imm & M32, {0x28: "<B", 0x29: "<H", 0x2B: "<I", 0x3F: "<Q"}[op], r[rt])
        else:
            raise AssertionError(f"{at:#x}: {w:#010x} is not supported")
        if dest:
            r[dest] = value
        return nxt

    def run(self, limit=20000):
        """Step until STOP, or a wait that needs native code."""
        while self.tick < limit:
            result = self.call(self.vm["step"], self.VM)
            if result == 1 or self.steps and self.steps[-1][2] == NAMES["WAIT_NATIVE"]:
                return self.steps
            self.tick += 1
        raise AssertionError("no STOP")


def audit():
    found = {}
    for path in sorted(effect_script.AUDIT.glob("overlay-group11-file*.bin")):
        cid = int(path.stem[-5:])
        if effect_script.handlers(effect_script.load(cid)):
            found[cid] = effect_script.inspect(cid)
    return found


@unittest.skipUnless((effect_script.AUDIT / "overlay-group11-file09209.bin").is_file(), "needs build/overlay-audit")
class OriginalTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.vms = audit()

    def test_inventory(self):
        self.assertEqual(len(self.vms), 80)
        self.assertEqual([c for c, v in self.vms.items() if v["variant"] == "gated"],
                         [9490, *range(9587, 9591), *range(9599, 9604)])
        self.assertFalse([c for c, v in self.vms.items() if v["unresolved"] or not v["entries"]])

    def test_handler_lengths(self):
        """Compare LENGTHS with the pc increment in every handler of every image."""
        jumps = {NAMES[n] for n in ("GOTO", "GOTO_REG", "RETURN", "STOP")}
        for cid, vm in self.vms.items():
            bounds = vm["handlers"] + [vm["start"]]
            for op, (lo, hi) in enumerate(zip(bounds, bounds[1:])):
                code = struct.unpack_from(f"<{(hi - lo) // 4}I", vm["data"], lo - BASE)
                # addiu rt,rs,4n without the stack pointer. LOOP and CALL also
                # step their stacks by one, which is not a multiple of 4.
                steps = {w & 0xFFFF for w in code if w >> 26 == 9 and w >> 21 & 31 not in (0, 29) and w & 0xFFFF in range(4, 28, 4)}
                self.assertEqual(steps, set() if op in jumps else {4 * LENGTHS[op]}, (cid, OPS[op][0]))

    def test_round_trip(self):
        for cid, vm in self.vms.items():
            blocks = effect_script.assemble(effect_script.disassemble(vm["data"], vm["entries"]))
            self.assertEqual(effect_script.mismatches(blocks, vm["data"]), [], cid)
            covered = {a for start, code in blocks for a in range(start, start + len(code), 4)}
            walked = effect_script.walk(vm["data"], vm["entries"])
            self.assertEqual(covered, {a + 4 * i for a, ins in walked.items() for i in range(LENGTHS[ins[0]])}, cid)

    def test_a_changed_word_is_reported(self):
        vm = self.vms[9209]
        text = effect_script.disassemble(vm["data"], [0x01B00740])
        changed = text.replace("WAIT                   55", "WAIT                   56")
        self.assertNotEqual(text, changed)
        self.assertEqual(effect_script.mismatches(effect_script.assemble(changed), vm["data"]), [0x01B00740])

    def test_09209(self):
        vm = self.vms[9209]
        self.assertEqual(vm["entries"], [0x01B00740, 0x01B00A90])
        for entry, count in zip(vm["entries"], (37, 73)):
            steps = list(effect_script.trace(vm["data"], entry))
            self.assertEqual(len(steps), count)
            self.assertEqual((steps[-1][0], steps[-1][2]), (741, NAMES["STOP"]))
        ticks = [(t, w[0]) for t, _, op, _, w in effect_script.trace(vm["data"], 0x01B00740) if op == NAMES["ON_TICK"]]
        self.assertEqual(ticks, [(397, 0x01B038B8), (562, 0)])

    def test_scripts_on_the_original_interpreters(self):
        """Each image runs its own scripts on its own loop, with frames available."""
        for cid, vm in self.vms.items():
            for entry in vm["entries"]:
                model = [(t, a, op) for t, a, op, _, _ in effect_script.trace(vm["data"], entry)]
                ee = Ee(vm, entry, itertools.repeat(1), lambda a: 0).run()
                self.assertEqual(ee, model, (cid, hex(entry)))

    def test_control_flow_on_both_interpreters(self):
        """The scripts above never loop or call, so run a test script as well."""
        blocks = effect_script.assemble(CONTROL)
        for cid, pattern in itertools.product((9206, 9490), ((1,), (0, 1), (1, 1, 0), (2, 0, 0))):
            vm = self.vms[cid]
            data = bytearray(vm["data"])
            for addr, code in blocks:
                data[addr - BASE:addr - BASE + len(code)] = code
            for answer in (0, 1):
                frames = itertools.cycle(pattern) if vm["variant"] == "gated" else None
                model = [(t, a, op) for t, a, op, _, _ in
                         effect_script.trace(bytes(data), 0x01B00100, frames, lambda a: answer)]
                ee = Ee(vm, 0x01B00100, itertools.cycle(pattern), lambda a: answer, data).run()
                self.assertEqual(ee, model, (cid, pattern, answer))


if __name__ == "__main__":
    unittest.main()
