"""Small synthetic MIPS objects, independent of the PS2 compiler and disc."""
import json
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
import unittest
from unittest.mock import patch

from tools import port_functions as fn
from tools import port_units as port


def words(*values):
    return struct.pack(f"<{len(values)}I", *values)


def reference(text):
    return {".text": (0x100000, text), ".reginfo": (0, words(0, 0, 0, 0, 0, 0x580000))}


class RelocationTest(unittest.TestCase):
    def test_external_gp_relative_references(self):
        obj = port.Object(words(0x8f820004, 0xaf82fffc, 11, 12), {},
                          [(0, port.GPREL16, "args"), (4, port.GPREL16, "args")], {}, 0)
        block = words(0x8f8285c0, 0xaf8285b8, 11, 12)
        self.assertEqual(port.locate(obj, reference(block))[1]["args"], 0x5785bc)
        with self.assertRaisesRegex(ValueError, "inconsistent"):
            port.locate(obj, reference(words(0x8f8285c0, 0xaf8285bc, 11, 12)))
        obj.relocations[0] = (0, port.GPREL16, ".sdata")
        with self.assertRaisesRegex(ValueError, "unsupported"):
            port.locate(obj, reference(block))

    def test_short_function_bracketed_by_two_other_objects(self):
        body = words(0x03e00008, 0)
        obj = port.Object(body, {"stub": 0}, [], {}, 0)
        rows = [("a", 0x1000, 4), ("stub", 0x1008, 8), ("b", 0x1010, 8)]
        anchors = {"a": 0x100000, "b": 0x100010}

        def place(data, starts=anchors):
            return dict(fn.bounded_matches({"u:stub": obj}, {}, reference(data),
                                           fn.neighbours(rows), starts))

        text = words(42, 0) + body + body
        self.assertEqual(place(text)["u:stub"][1]["start"], "0x100008")
        self.assertFalse(place(text, {"a": 0x100000}))
        self.assertFalse(place(text, {**anchors, "b": 0x100014}))
        self.assertFalse(place(words(42, 1) + body + body))
        self.assertFalse(place(words(42, 0, 0, 0) + body))

    def test_unreferenced_initializer_requires_a_unique_aligned_location(self):
        data = words(1, 0, 0x43, 0)
        obj = port.Object(words(11, 12, 13, 14), {}, [], {".data": (data, [])}, 0)
        target = reference(obj.text)
        target[".data"] = (0x500000, words(0) + data)
        self.assertEqual(port.locate(obj, target)[0]["data"], "0x500004")
        for ambiguous in (data + data, b"x" + data, data[:-1]):
            target[".data"] = (0x500000, ambiguous)
            with self.assertRaisesRegex(ValueError, "no address for .data"):
                port.locate(obj, target)

    def test_signed_carry_and_shared_low(self):
        # The addend is +8. The target low changes sign across 0x8000.
        obj = port.Object(words(0x3c020000, 0x3c030000, 0x24420008, 0x2463000c), {},
                          [(0, port.HI16, "table"), (4, port.HI16, "table"),
                           (8, port.LO16, "table"), (12, port.LO16, "table")], {}, 0)
        block = words(0x3c020057, 0x3c030057, 0x24428004, 0x24638008)
        values = port.resolve_relocations(obj, 0x100000, block, 0)
        self.assertEqual(values["table"], 0x567ffc)
        with self.assertRaisesRegex(ValueError, "HI16/LO16"):
            port.resolve_relocations(obj, 0x100000, block[:-4] + words(0x2463800c), 0)

    def test_unpaired_high_and_conflicting_calls(self):
        obj = port.Object(words(0, 0), {}, [(0, port.HI16, "x")], {}, 0)
        with self.assertRaisesRegex(ValueError, "HI16/LO16"):
            port.resolve_relocations(obj, 0, obj.text, 0)
        obj.relocations = [(0, port.J26, "call"), (4, port.J26, "call")]
        with self.assertRaisesRegex(ValueError, "inconsistent relocation"):
            port.resolve_relocations(obj, 0, words(0x0c041000, 0x0c041004), 0)

    def test_jump_addend_and_global_pointer(self):
        obj = port.Object(words(0x0c000001, 0xc780c004), {},
                          [(0, port.J26, "call"), (4, port.LITERAL, ".lit4")], {}, 0x4000)
        block = words(0x0c040005, 0xc7808104)
        values = port.resolve_relocations(obj, 0x100000, block, 0x580000)
        self.assertEqual(values["call"], 0x100010)
        self.assertEqual(values[".lit4"], 0x578100)

    def test_address_mask_does_not_hide_changed_opcode(self):
        fixed = words(1, 2, 3, 4, 5, 6, 7)
        obj = port.Object(fixed + words(0x0c000000), {}, [(28, port.J26, "call")], {}, 0)
        block = fixed + words(0x0c040000)
        entry, refs = port.locate(obj, reference(words(0) + block))
        self.assertEqual(entry["start"], "0x100004")
        self.assertEqual(refs["call"], 0x100000)
        for data in (fixed + words(0x08040000), words(8) + block[4:]):
            with self.assertRaisesRegex(ValueError, "no matching text"):
                port.locate(obj, reference(data))
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            port.locate(obj, reference(block + block))

    def test_jump_table_is_relocated_and_compared(self):
        fixed = words(1, 2, 3, 4, 5, 6)
        table = ".rodata.cjt0"
        obj = port.Object(fixed + words(0x3c020000, 0x24420000), {"start": 0},
                          [(24, port.HI16, table), (28, port.LO16, table)],
                          {table: (words(8), [(0, port.R32, ".text")])}, 0)
        target = reference(fixed + words(0x3c020055, 0x24420100))
        target[".rodata"] = (0x550100, words(0x100008))
        entry, values = port.locate(obj, target)
        self.assertEqual(entry["jump_tables"], ["0x550100"])
        self.assertEqual(values, {"start": 0x100000})
        target[".rodata"] = (0x550100, words(0x10000c))
        with self.assertRaisesRegex(ValueError, "mismatch"):
            port.locate(obj, target)


class FunctionTest(unittest.TestCase):
    def test_neighbours_require_two_anchors_and_a_complete_unchanged_run(self):
        body = words(0x03e00008, 0)
        left, right = words(1) * 16, words(2) * 16
        obj = port.Object(left + body * 2 + right + body,
                          {"a": 0, "b": 64, "c": 72, "d": 80, "e": 144}, [], {}, 0,
                          {"a": 64, "b": 8, "c": 8, "d": 64, "e": 8})
        with patch.object(fn, "read_object", return_value=obj):
            def discover(text):
                return fn.discover_functions(dict(units={}, symbols={}), {"unit": Path(__file__)},
                                             {}, reference(text))[0]["functions"]

            matched = discover(words(7) + obj.text)
            self.assertEqual(set(matched), {"a", "b", "c", "d"})
            self.assertEqual(matched["b"]["start"], "0x100044")
            self.assertEqual(matched["c"]["start"], "0x10004c")
            self.assertEqual(set(discover(left + body + bytes(8) + right)), {"a", "d"})
            self.assertEqual(set(discover(left + body * 3 + right)), {"a", "d"})

    def test_literal_normalization_and_bounds(self):
        obj = port.Object(words(0xc782c004), {"f": 0}, [(0, port.LITERAL, ".lit4")],
                          {".lit4": (words(3, 5), [])}, 0x4000, {"f": 4})
        frag = fn.fragment(obj, "f")
        self.assertEqual(frag.text, words(0xc7820004))
        self.assertEqual(frag.gp, 0)
        self.assertEqual(obj.text, words(0xc782c004))
        obj.text = words(0xc782c008)
        with self.assertRaisesRegex(ValueError, "outside .lit4"):
            fn.fragment(obj, "f")
        obj.extras[".lit4"] = words(3, 5), [(0, port.R32, "external")]
        with self.assertRaisesRegex(ValueError, "relocated literal pool"):
            fn.fragment(obj, "f")

    def test_fragment_rebases_jumps_and_tables_within_symbol_size(self):
        table = ".rodata.cjt7"
        parent = port.Object(words(0, 0x08000002, 0x0c000005, 0x3c020000, 0x24420000, 0, 0),
                             {"run": 4, "next": 20},
                             [(4, port.J26, ".text"), (8, port.J26, ".text"),
                              (12, port.HI16, table), (16, port.LO16, table)],
                             {table: (words(8), [(0, port.R32, ".text")])}, 0, {"run": 16})
        obj = fn.fragment(parent, "run")
        self.assertEqual(obj.text, words(0x08000001, 0x0c000000, 0x3c020000, 0x24420000))
        self.assertEqual(obj.relocations[:2], [(0, port.J26, ".text"), (4, port.J26, "next")])
        self.assertEqual(obj.extras[".rodata.cjt0"][0], words(4))
        parent.extras[table] = words(20), [(0, port.R32, ".text")]
        with self.assertRaisesRegex(ValueError, "outside function"):
            fn.fragment(parent, "run")
        with self.assertRaisesRegex(ValueError, "missing sized"):
            fn.fragment(parent, "next")

    def test_callback_addresses_follow_registers_and_signed_low_halves(self):
        # Two callbacks above 0x7fff. REL records need not follow instruction order.
        code = words(0, 0x3c020001, 0x3c030001, 0x24648010, 0x24458000)
        obj = port.Object(code.ljust(0x8018, b"\0"), {"run": 4, "a": 0x8000, "b": 0x8010},
                          [(12, port.LO16, ".text"), (16, port.LO16, ".text"),
                           (4, port.HI16, ".text"), (8, port.HI16, ".text")],
                          {}, 0, {"run": 16, "a": 8, "b": 8})
        part = fn.fragment(obj, "run")
        self.assertEqual(part.text, words(0x3c020000, 0x3c030000, 0x24640000, 0x24450000))
        target = words(0x3c020021, 0x3c030023, 0x24640120, 0x24458000)
        values = port.resolve_relocations(part, 0x100000, target, 0)
        self.assertEqual((values["a"], values["b"]), (0x208000, 0x230120))
        obj.definitions["alias"] = 0x8000
        with self.assertRaisesRegex(ValueError, "unresolved local"):
            fn.fragment(obj, "run")

    def test_callback_with_alternative_highs_and_repeated_low(self):
        # Both paths load t0. Two ADDIU instructions consume it without
        # overwriting it, and both must name the same callback.
        code = words(0x14800003, 0x3c080000, 0x10800001, 0x3c080000,
                     0x25020018, 0x25030018, 0x03e00008, 0)
        obj = port.Object(code, {"run": 0, "callback": 24},
                          [(12, port.HI16, ".text"), (4, port.HI16, ".text"),
                           (16, port.LO16, ".text"), (20, port.LO16, ".text")],
                          {}, 0, {"run": 24, "callback": 8})
        part = fn.fragment(obj, "run")
        self.assertEqual([name for _, _, name in part.relocations], ["callback"] * 4)
        block = words(0x14800003, 0x3c080021, 0x10800001, 0x3c080021, 0x25028010, 0x25038010)
        self.assertEqual(port.resolve_relocations(part, 0x100000, block, 0)["callback"], 0x208010)
        obj.text = code[:20] + words(0x25030000) + code[24:]
        with self.assertRaisesRegex(ValueError, "unpaired local"):
            fn.fragment(obj, "run")
        obj.text = code[:16] + words(0x25080018) + code[20:]
        with self.assertRaisesRegex(ValueError, "unpaired local"):
            fn.fragment(obj, "run")

    def test_callback_requires_a_complete_pair_and_a_sized_entry_point(self):
        obj = port.Object(words(0x3c020000, 0x2442000c, 0, 0), {"run": 0, "other": 8},
                          [(0, port.HI16, ".text"), (4, port.LO16, ".text")],
                          {}, 0, {"run": 8, "other": 8})
        with self.assertRaisesRegex(ValueError, "unresolved local"):
            fn.fragment(obj, "run")
        obj.relocations.pop()
        with self.assertRaisesRegex(ValueError, "unpaired local"):
            fn.fragment(obj, "run")

    def test_trailing_high_requires_an_unambiguous_low_addend(self):
        hi, lo = (0, port.HI16, "x"), (4, port.LO16, "x")
        text = words(0x3c020000, 0x24420008, 0x2442000c)
        self.assertEqual(fn.pair_highs(text, [lo, hi]), [hi, lo])
        different = [lo, (8, port.LO16, "x"), hi]
        self.assertEqual(fn.pair_highs(text, different.copy()), different)

    def test_trailing_high_for_second_field_of_same_object(self):
        text = words(0x3c030000, 0x8c680000, 0x3c020000, 0x3c050000, 0x8c490010)
        first = [(0, port.HI16, "info"), (4, port.LO16, "info")]
        hi, lo = (8, port.HI16, "info"), (16, port.LO16, "info")
        unordered = first + [lo, hi]
        self.assertEqual(fn.pair_highs(text, unordered), first + [hi, lo])
        clobbered = text[:12] + words(0x3c020000) + text[16:]
        self.assertEqual(fn.pair_highs(clobbered, unordered), unordered)

    def test_branch_delay_slot_and_fallthrough_share_high(self):
        hi = (4, port.HI16, "battle")
        others = [(12, port.HI16, "battle"), (16, port.LO16, "battle"),
                  (20, port.HI16, "battle"), (24, port.LO16, "battle")]
        text = words(0x14820003, 0x3c020000, 0x240200ff, 0x3c020000,
                     0x245e0000, 0x3c020000, 0x8043003b)
        relocs = others + [hi]
        self.assertEqual(fn.pair_highs(text, relocs), [hi] + others)
        for bad in (words(0x14820002) + text[4:], text[:12] + words(0x3c030000) + text[16:]):
            self.assertEqual(fn.pair_highs(bad, relocs), relocs)

    def test_interleaved_window_arguments_keep_their_own_low_addends(self):
        hi = (0, port.HI16, "rect")
        lo = (20, port.LO16, "rect")
        second = [(4, port.HI16, "rect"), (24, port.LO16, "rect")]
        text = words(0x3c070000, 0x3c080000, 0x3c090000, 0xffb00000,
                     0x24a50000, 0x24e70000, 0x25080002)
        unordered = [lo] + second + [hi]
        ordered = fn.pair_highs(text, unordered)
        self.assertEqual(ordered, [hi, lo] + second)
        linked = port.relocate(text, ordered, {"rect": 0x307ffe})
        self.assertEqual(linked[:8], words(0x3c070030, 0x3c080031))
        for ins in (0x24a70000, 0x0c000000, 0x10000003):
            bad = text[:12] + words(ins) + text[16:]
            self.assertEqual(fn.pair_highs(bad, unordered), unordered)

    def test_repeated_string_loads_in_call_delay_slots(self):
        text = words(0x3c100000, 0x0c000000, 0x26100000,
                     0x3c100000, 0x0c000000, 0x26100000,
                     0x3c040000, 0x0c000000, 0x24840020)
        hi = [(pc, port.HI16, ".rodata") for pc in (0, 12, 24)]
        lo = [(pc, port.LO16, ".rodata") for pc in (8, 20, 32)]
        self.assertEqual(fn.pair_highs(text, lo + hi[::-1]),
                         [row for pair in zip(hi, lo) for row in pair])
        # JAL modifies ra before executing the delay slot.
        bad = words(0x3c1f0000, 0x0c000000, 0x27ff0000) + text[12:]
        self.assertIsNone(fn.local_low(bad, 0, [(8, 0)]))

    def test_short_function_requires_address_and_unchanged_instructions(self):
        obj = port.Object(words(0x03e00008, 0), {"leaf": 0}, [], {}, 0)
        target = reference(obj.text * 2)
        with self.assertRaisesRegex(ValueError, "without an address"):
            fn.find_function(obj, target, None)
        self.assertEqual(fn.find_function(obj, target, 0x100008)[1], {"leaf": 0x100008})
        with self.assertRaisesRegex(ValueError, "changed instructions"):
            fn.find_function(obj, target, 0x100004)
        with self.assertRaisesRegex(ValueError, "invalid function address"):
            fn.find_function(obj, target, 0x10000c)

    def test_projected_accessor_requires_known_operands_and_global_uniqueness(self):
        anchor = words(1) * 16
        leaf = words(0x3c020000, 0x03e00008, 0x24420000)
        obj = port.Object(anchor + leaf, {"anchor": 0, "leaf": 64},
                          [(64, port.HI16, "table"), (72, port.LO16, "table")],
                          {}, 0, {"anchor": 64, "leaf": 12})
        linked = words(0x3c020021, 0x03e00008, 0x24428000)

        def discover(data, symbols):
            with patch.object(fn, "read_object", return_value=obj):
                layout = dict(units={}, symbols=symbols)
                return fn.discover_functions(layout, {"u": Path(__file__)}, {}, reference(data))[0]

        symbols = {"table": "0x208000"}
        found = discover(anchor + linked, symbols)
        self.assertEqual(found["functions"]["leaf"]["start"], "0x100040")
        for data, known in [(anchor + linked, {}), (anchor + linked, {"table": "0x208004"}),
                            (linked + anchor + linked, symbols), (anchor + bytes(8) + linked, symbols)]:
            with self.subTest(data=data, known=known):
                self.assertNotIn("leaf", discover(data, known)["functions"])

    def test_direct_call_can_locate_a_shifted_short_function_inside_a_gap(self):
        left, right = words(1) * 16, words(2) * 16
        body = words(0x27bdfff0, 0xffbf0000, 0x0c000000, 0, 0xdfbf0000, 0x03e00008, 0x27bd0010)
        obj = port.Object(left + body + right, {"a": 0, "f": 64, "b": 92},
                          [(72, port.J26, "helper")], {}, 0, {"a": 64, "f": 28, "b": 64})
        linked = body[:8] + words(0x0c040000) + body[12:]

        def discover(prefix, suffix):
            text = prefix + left + bytes(8) + linked + bytes(12) + suffix
            with patch.object(fn, "read_object", return_value=obj):
                return fn.discover_functions(dict(units={}, symbols={"helper": "0x100000"}),
                                             {"u": Path(__file__)}, {}, reference(text))[0]["functions"]

        call = words(0x0c040014, 0)
        self.assertEqual(discover(call, right)["f"]["start"], "0x100050")
        self.assertNotIn("f", discover(bytes(8), right))
        self.assertNotIn("f", discover(call, bytes(64)))

    def test_short_unknown_relocation_needs_incoming_evidence_and_unique_masked_code(self):
        anchor = words(1) * 16
        body = words(0x27bdfff0, 0xffbf0000, 0x0c000000, 0, 0xdfbf0000, 0x03e00008, 0x27bd0010)
        obj = port.Object(anchor + body, {"a": 0, "f": 64}, [(72, port.J26, "callee")],
                          {}, 0, {"a": 64, "f": 28})
        linked = body[:8] + words(0x0c040100) + body[12:]

        def discover(prefix, extra=b"", table=b""):
            target = reference(prefix + anchor + linked + extra)
            target[".data"] = (0x200000, table)
            with patch.object(fn, "read_object", return_value=obj):
                return fn.discover_functions(dict(units={}, symbols={}), {"u": Path(__file__)},
                                             {}, target)[0]

        call = words(0x0c040012, 0)
        self.assertEqual(discover(call)["symbols"]["callee"], "0x100400")
        self.assertNotIn("f", discover(bytes(8))["functions"])
        self.assertNotIn("f", discover(call, body)["functions"])
        table = words(0x100008, 0x100048, 0x100008)
        self.assertIn("f", discover(bytes(8), table=table)["functions"])
        self.assertNotIn("f", discover(bytes(8), table=table[:-4])["functions"])

    def test_new_callee_resolves_a_disputed_external_in_the_same_run(self):
        def block(marker, address=0):
            return words(0x0c000000 | (address >> 2)) + words(marker) * 15

        obj = port.Object(block(1) + block(2) + block(3) + words(0x0c000000, 0),
                          {"caller": 0, "same": 64, "other": 128, "leaf": 192},
                          [(0, port.J26, "leaf"), (64, port.J26, "external"),
                           (128, port.J26, "external"), (192, port.J26, "external")],
                          {}, 0, {"caller": 64, "same": 64, "other": 64, "leaf": 8})
        ref = reference(block(1, 0x1000c0) + block(2, 0x100100) + block(3, 0x100200)
                        + words(0x0c040040, 0))
        with patch.object(fn, "read_object", return_value=obj):
            compiled = {"unit": Path(__file__)}
            layout, rejected = fn.discover_functions(dict(units={}, symbols={}), compiled, {}, ref)
            self.assertEqual(set(layout["functions"]), {"caller", "same", "leaf"})
            self.assertEqual(layout["symbols"], {"external": "0x100100"})
            self.assertEqual(set(rejected), {"unit:other"})
            self.assertEqual(fn.discover_functions(layout, compiled, {}, ref)[0], layout)

    def test_whole_unit_promotion_preserves_function_address(self):
        entry = dict(start="0x100000", size="0x20")
        layout = dict(units={"unit": entry}, symbols={},
                      functions={"run": dict(unit="unit", start="0x100010", size="0x10")})
        obj = port.Object(bytes(32), {"run": 16}, [], {}, 0)
        whole = {"unit": (obj, entry, {"run": 0x100010})}
        self.assertEqual(fn.discover_functions(layout, {}, whole, {})[0]["functions"], {})
        layout["functions"]["run"]["start"] = "0x100014"
        with self.assertRaisesRegex(ValueError, "changed address"):
            fn.discover_functions(layout, {}, whole, {})


class LayoutTest(unittest.TestCase):
    def setUp(self):
        self.obj = port.Object(bytes(32), {}, [], {}, 0)
        self.entry = dict(start="0x100000", size="0x20")

    def test_pins_win_and_definitions_replace_external_addresses(self):
        layout = dict(units={"old": self.entry}, symbols={"run": "0x100080"}, defines=["FLAG"])
        new = port.Object(bytes(32), {"run": 0}, [], {}, 0)
        found = {"old": (self.obj, self.entry, {"run": 0x100080}),
                 "new": (new, dict(start="0x100080", size="0x20"), {"run": 0x100080}),
                 "other": (self.obj, dict(start="0x100100", size="0x20"), {"run": 0x200000}),
                 "overlap": (self.obj, dict(start="0x100010", size="0x20"), {})}
        skipped = {}
        result = port.merge(layout, found, skipped)
        self.assertEqual(result["defines"], ["FLAG"])
        self.assertEqual(result["symbols"], {})
        self.assertEqual(list(result["units"]), ["old", "new"])
        self.assertEqual(set(skipped), {"other", "overlap"})
        self.assertEqual(layout["symbols"], {"run": "0x100080"})

    def test_no_arbitrary_choice_of_conflicting_external(self):
        found = {"a": (self.obj, self.entry, {"data": 0x300000}),
                 "b": (self.obj, dict(start="0x110000", size="0x20"), {"data": 0x300004})}
        for order in (found, dict(reversed(list(found.items())))):
            result = port.merge(dict(units={}, symbols={}), order, {})
            self.assertEqual(result, dict(units={}, symbols={}))

    def test_pool_identity_and_atomic_neighbour_conflict(self):
        obj = port.Object(bytes(8), {}, [], {".rodata": (words(1, 2), [])}, 0)
        first = dict(start="0x100000", size="0x8", rodata="0x550100")
        second = dict(start="0x100008", size="0x8", rodata="0x550100")
        found = {"unit:f": (obj, first, {}), "unit:g": (obj, second, {})}
        base = dict(units={}, symbols={})
        self.assertEqual(set(port.merge(base, found, {})["units"]), set(found))
        second["rodata"] = "0x550200"
        self.assertFalse(port.merge(base, found, {})["units"])
        second["rodata"] = first["rodata"]
        found["other:h"] = (obj, dict(second, start="0x100010"), {})
        self.assertFalse(port.merge(base, found, {})["units"])
        del found["other:h"]
        found["unit:g"][2]["symbol"] = 0x200000
        base["symbols"]["symbol"] = "0x300000"
        self.assertFalse(port.merge(base, found, {}, groups=[found])["units"])

    def test_failed_link_does_not_publish(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            layout = root / "target.json"
            original = dict(units={}, symbols={})
            layout.write_text(json.dumps(original))
            with (patch.object(port, "Path", side_effect=lambda p: root / p),
                  patch.object(port, "source_units", return_value=[]),
                  patch.object(port, "sections", return_value={}),
                  patch.object(port, "compile_units", return_value={}),
                  patch.object(port, "discover", return_value=(dict(units={"new": self.entry}), {})),
                  patch.object(port, "verify", side_effect=ValueError("link failed")),
                  patch("builtins.print")):
                with self.assertRaisesRegex(ValueError, "link failed"):
                    port.port("trial", b"", layout, apply=True)
            self.assertEqual(json.loads(layout.read_text()), original)


@unittest.skipUnless(all(shutil.which("mipsel-linux-gnu-" + tool) for tool in ("as", "ld", "nm")),
                     "requires MIPS binutils")
class LinkTest(unittest.TestCase):
    def test_self_referencing_writable_data(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            obj = root / "probe.o"
            subprocess.run(["mipsel-linux-gnu-as", "-EL", "-march=r5900", "-mabi=eabi",
                            "-G0", "-no-pad-sections", "-o", obj, "-"], text=True, check=True, input="""
                .set noreorder
                .text
                .globl bins
                .type bins,@function
                bins:
                lui $2, %hi(.data)
                addiu $2, $2, %lo(.data)
                .space 16
                jr $31
                nop
                .size bins, .-bins
                .data
                .word .data+4, .data
            """)
            target = reference(words(0x3c020056, 0x24428000, 0, 0, 0, 0, 0x03e00008, 0))
            target[".data"] = (0x558000, words(0x558004, 0x558000))
            objs = {"unit": obj}
            layout, _ = port.discover(dict(units={}, symbols={}), objs, target, {})
            self.assertEqual(layout["units"]["unit"]["data"], "0x558000")
            checked, _ = port.build("trial", layout, root, target, objs)
            self.assertEqual([r["section"] for r in checked], [".text", ".data"])
            target[".data"] = (0x558000, words(0x558004, 0x558004))
            with self.assertRaisesRegex(ValueError, "mismatch"):
                port.locate(port.read_object(obj.read_bytes()), target)
            with self.assertRaisesRegex(ValueError, "mismatch"):
                port.build("trial", layout, root, target, objs)
            del layout["units"]["unit"]["data"]
            with self.assertRaisesRegex(ValueError, ".data differs"):
                port.build("trial", layout, root, target, objs)

    def test_link_shared_rodata_and_gp_literals_once(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            obj = root / "probe.o"
            subprocess.run(["mipsel-linux-gnu-as", "-EL", "-march=r5900", "-mabi=eabi",
                            "-G0", "-no-pad-sections", "-o", obj, "-"], text=True, check=True, input="""
                .set noreorder
                .text
                .irp name,first,second
                .globl \\name
                .type \\name,@function
                \\name:
                lui $2, %hi(.rodata)
                addiu $2, $2, %lo(.rodata)
                .word 0xc7820004
                .reloc \\name+8, R_MIPS_LITERAL, .lit4
                jr $31
                nop
                .size \\name, .-\\name
                .endr
                .section .rodata,"a"
                .word 7, 9
                .section .lit4,"a"
                .word 3, 5
            """)
            target = reference(words(0x3c020055, 0x24420100, 0xc782f008, 0x03e00008, 0) * 2)
            target[".rodata"] = (0x550100, words(7, 9))
            target[".lit4"] = (0x57f004, words(3, 5))
            base = dict(units={}, symbols={"first": "0x100000", "second": "0x100014"})
            objs = {"unit": obj}
            layout, skipped = fn.discover_functions(base, objs, {}, target)
            self.assertFalse(skipped)
            checked, _ = port.build("trial", layout, root, target, objs)
            self.assertEqual([r["section"] for r in checked], [".text", ".text", ".rodata", ".lit4"])
            self.assertNotIn("function", checked[-1])
            target[".lit4"] = (0x57f004, words(4, 5))
            with self.assertRaisesRegex(ValueError, "mismatch"):
                port.build("trial", layout, root, target, objs)
            layout["functions"]["second"]["lit4"] = "0x57f008"
            with self.assertRaisesRegex(ValueError, "conflicting .lit4"):
                port.build("trial", layout, root, target, objs)

    def test_link_moved_callee_and_switch_without_changed_sibling(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            obj = root / "probe.o"
            subprocess.run(["mipsel-linux-gnu-as", "-EL", "-march=r5900", "-mabi=eabi",
                            "-G0", "-no-pad-sections", "-o", obj, "-"], text=True, check=True, input="""
                .set noreorder
                .text
                .globl sibling, caller, callee
                .type sibling,@function
                sibling:
                addiu $2, $0, 42
                .size sibling, .-sibling
                .type caller,@function
                caller:
                lui $2, %hi(.rodata.cjt0)
                addiu $2, $2, %lo(.rodata.cjt0)
                jal callee
                nop
                .Lcase:
                .rept 10
                addiu $3, $3, 1
                .endr
                jr $31
                nop
                .size caller, .-caller
                .type callee,@function
                callee:
                jr $31
                nop
                .size callee, .-callee
                .section .rodata.cjt0,"a"
                .word .Lcase
            """)
            leaf = words(0x03e00008, 0)
            caller = words(0x3c020055, 0x24420100, 0x0c040012, 0) + words(0x24630001) * 10 + leaf
            target = reference(caller + leaf * 2)
            target[".rodata"] = (0x550100, words(0x100010))
            objs = {"probe": obj}
            base, whole = port.discover(dict(units={}, symbols={}), objs, target, {})
            self.assertFalse(base["units"])
            layout, skipped = fn.discover_functions(base, objs, whole, target)
            self.assertEqual(set(skipped), {"probe:sibling"})
            self.assertEqual(layout["symbols"], {})
            self.assertEqual(layout["functions"]["callee"]["start"], "0x100048")
            self.assertEqual(fn.discover_functions(layout, objs, whole, target)[0], layout)
            checked, functions = port.build("trial", layout, root, target, objs)
            self.assertEqual([r["function"] for r in checked], ["caller", "callee", "caller"])
            self.assertEqual(set(functions), {"caller", "callee"})
            target[".text"] = (0x100000, caller + leaf + bytes(8))
            with self.assertRaisesRegex(ValueError, "mismatch"):
                port.build("trial", layout, root, target, objs)
            layout["units"]["probe"] = {}
            with self.assertRaisesRegex(ValueError, "already covered"):
                port.build("trial", layout, root, target, objs)

    def test_from_elf_relocations_to_verified_image(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            obj = root / "probe.o"
            subprocess.run(["mipsel-linux-gnu-as", "-EL", "-march=r5900", "-mabi=eabi",
                            "-G0", "-no-pad-sections", "-o", obj, "-"], text=True, check=True, input="""
                .set noreorder
                .text
                .globl run
                run:
                lui $2, %hi(.rodata.cjt0)
                addiu $2, $2, %lo(.rodata.cjt0)
                jal external
                nop
                .Lnext:
                addiu $3, $0, 7
                addiu $4, $0, 10
                jr $31
                nop
                .section .rodata.cjt0,"a"
                .word .Lnext
            """)
            target = reference(words(0x3c020055, 0x24420100, 0x0c040040, 0,
                                     0x24030007, 0x2404000a, 0x03e00008, 0))
            target[".rodata"] = (0x550100, words(0x100010))
            objs = {"probe": obj}
            layout, _ = port.discover(dict(units={}, symbols={}), objs, target, {})
            self.assertEqual(layout["symbols"], {"external": "0x100100"})
            self.assertEqual(layout["units"]["probe"]["jump_tables"], ["0x550100"])
            checked, functions = port.build("probe", layout, root, target, objs)
            self.assertEqual(len(checked), 2)
            self.assertEqual(int(functions["run"], 16), 0x100000)
            rerun, _ = port.discover(layout, objs, target, {})
            self.assertEqual(rerun, layout)
            layout["symbols"]["external"] = "0x100104"
            with self.assertRaisesRegex(ValueError, "mismatch"):
                port.build("probe", layout, root, target, objs)
