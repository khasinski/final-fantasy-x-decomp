"""Instruction comparisons and cross-release grouping without commercial inputs."""
import copy
from pathlib import Path
import struct
import unittest
from unittest.mock import patch

from tools import port_units as port
from tools import target_diff as diff


def words(*values):
    return struct.pack(f"<{len(values)}I", *values)


def analyze(obj, target, symbols=None, units=None):
    ref = {".text": (0x100000, target), ".reginfo": (0, bytes(24))}
    layout = dict(units=units or {}, symbols=symbols or {})
    original = copy.deepcopy(layout)
    with patch.object(diff, "read_object", return_value=obj), patch.object(diff, "sections", return_value=ref):
        result = diff.analyze("trial", b"elf", layout, {"probe": Path(__file__)})
    assert layout == original
    return result


class InstructionTests(unittest.TestCase):
    def test_constants_include_zero_move_and_signed_addiu(self):
        item = diff.classify(0x2404ffff, 0x202d)
        self.assertEqual(item, dict(kind="constant", register=4, before=-1, after=0))
        self.assertEqual(diff.classify(0x2404ffff, 0x282d)["kind"], "other")
        self.assertEqual(diff.classify(0x3404ffff, 0x34040005)["before"], 65535)
        self.assertEqual(diff.classify(0x2484ffff, 0x24840001)["kind"], "immediate")

    def test_offsets_comparisons_and_branches(self):
        item = diff.classify(0x8c82fff0, 0x8c82ffdc)
        self.assertEqual(item["after"] - item["before"], -20)
        self.assertEqual(item["kind"], "memory_offset")
        self.assertEqual(diff.classify(0x8fa40008, 0x8fa40010)["kind"], "address")
        self.assertEqual(diff.classify(0x2a220082, 0x2a22007b)["kind"], "comparison")
        item = diff.classify(0x1080fffd, 0x14800001)
        self.assertEqual((item["before"], item["after"], item["old_displacement"]), ("beq", "bne", -12))
        self.assertEqual(diff.classify(0x14800001, 0)["after"], "nop")

    def test_relocation_masks_never_hide_changed_opcodes(self):
        masks = {0: port.MASK[port.J26], 4: port.MASK[port.LO16]}
        code = words(0x0c000000, 0x8c820000)
        counts, _ = diff.compare_body(code, words(0x0c040000, 0x8c820123), masks)
        self.assertFalse(counts)
        counts, _ = diff.compare_body(code, words(0x08040000, 0x8c820123), masks)
        self.assertEqual(counts, {"other": 1})


class BlockTests(unittest.TestCase):
    def setUp(self):
        self.code = words(*(0x24040000 + i for i in range(32)))
        self.extra = words(0x24070004, 0x24070005, 0x24070006)

    def scan(self, target, code=None, symbols=None, relocs=None, units=None):
        code = code or self.code
        obj = port.Object(code, {"run": 0}, relocs or [], {}, 0, {"run": len(code)})
        return analyze(obj, target, symbols, units)

    def test_insert_and_delete_with_shifted_unique_sequences(self):
        longer = self.code[:48] + self.extra + self.code[48:]
        for code, target, kind, before, after in (
                (self.code, longer, "insert", 0, 12), (longer, self.code, "delete", 12, 0)):
            result = self.scan(words(0) + target, code)
            row, = result["functions"]
            self.assertEqual((row["start"], row["evidence"]), ("0x100004", "sequences"))
            self.assertEqual((row["category"], row["target_bytes"]), ("block", len(target)))
            self.assertEqual(row["blocks"], [dict(kind=kind, compiled_offset="0x30", target_offset="0x30",
                                                  compiled_bytes=before, target_bytes=after)])
            self.assertEqual(row["aligned_words"], 32)
            self.assertEqual(result["operand_shifts"], [])

    def test_compensating_changes_and_relocation_after_gap(self):
        # The call moves with its delay slot. Its target is a relocation.
        code = self.code[:64] + words(0x0c000000, 0) + self.code[72:]
        target = code[:32] + self.extra + code[32:64] + words(0x0c040040, 0) + code[72:96] + code[108:]
        row, = self.scan(target, code, {"run": "0x100000"}, [(64, port.J26, "call")])["functions"]
        self.assertEqual(row["target_bytes"], len(code))
        self.assertEqual(row["aligned_words"], 29)
        self.assertEqual([(b["kind"], b["compiled_offset"], b["target_offset"]) for b in row["blocks"]],
                         [("insert", "0x20", "0x20"), ("delete", "0x60", "0x6c")])

    def test_replacement_and_changed_branch_displacement(self):
        code = words(0x1080000f) + self.code[4:]
        target = words(0x10800010) + code[4:48] + self.extra + code[56:]
        row, = self.scan(target, code, {"run": "0x100000"})["functions"]
        self.assertEqual(row["blocks"], [dict(kind="replace", compiled_offset="0x30", target_offset="0x30",
                                               compiled_bytes=8, target_bytes=12)])
        self.assertEqual(row["aligned_words"], 30)

    def test_alignment_is_bounded_by_next_symbol_and_text(self):
        shorter = self.code[:48] + self.code[60:]
        bound = dict(next=dict(start=hex(0x100000 + len(shorter)), size="0x10"))
        row, = self.scan(shorter + bytes(16), symbols={"run": "0x100000"}, units=bound)["functions"]
        self.assertEqual(row["target_bytes"], len(shorter))
        longer = self.code[:48] + self.extra + self.code[48:]
        self.assertFalse(self.scan(longer, symbols={"run": "0x100000"}, units=bound)["functions"])
        self.assertFalse(self.scan(self.code[:72], symbols={"run": "0x100000"})["functions"])

    def test_ambiguous_suffix_or_duplicate_body_is_not_a_block(self):
        target = self.code[:80] + self.extra + self.code[80:]
        self.assertFalse(self.scan(target * 2)["functions"])
        self.assertNotIn("block", self.scan(target + self.code[80:], symbols={"run": "0x100000"})["categories"])
        self.assertNotIn("block", self.scan(bytes(128), symbols={"run": "0x100000"})["categories"])

    def test_common_layout_deduplicates_releases_and_excludes_flat_edits(self):
        a = self.scan(self.code[:48] + self.extra + self.code[48:])
        alias = dict(a, target="same")
        self.assertFalse(diff.shared_changes([a, alias])["shared_blocks"])
        b = self.scan(self.code[:48] + words(17, 18, 19) + self.code[48:])
        result = diff.shared_changes([a, alias, dict(b, target="other", sha256="other")])
        self.assertFalse(result["shared"])
        self.assertFalse(result["operand_variants"])
        self.assertEqual(result["shared_blocks"][0]["releases"], [["trial", "same"], ["other"]])


class ReportTests(unittest.TestCase):
    def test_numeric_shifts_do_not_mix_constants_fields_or_stack(self):
        code = words(0x24040014, 0x24050018, 0x8c820014, 0x90830018,
                     0x8fa40014, 0x8fa50018, *([0] * 18))
        target = words(0x24040010, 0x24050014, 0x8c820010, 0x90830014,
                       0x8fa40010, 0x8fa50014, *([0] * 18))
        obj = port.Object(code, {"f": 0}, [], {}, 0, {"f": len(code)})
        result = analyze(obj, target, {"f": "0x100000"})
        groups = result["operand_shifts"]
        self.assertEqual([(g["kind"], g["delta"], len(g["sites"])) for g in groups],
                         [("constant", -4, 2), ("memory_offset", -4, 2)])
        self.assertEqual([s["offset"] for s in groups[1]["sites"]], ["0x8", "0xc"])
        self.assertFalse(result["repeated_offsets"])
        row = result["functions"][0]
        self.assertFalse(diff.operand_shifts([dict(row, reference_issue="unresolved")]))
        self.assertFalse(diff.operand_shifts([dict(row, changed_words=65)]))

    def test_diagnostic_line_argument_and_tail_call(self):
        code = words(0x24070480, 0x3c060000, 0x0c000000, 0x2405000a,
                     0, 0, 0x08000000, 0x2406048c)
        obj = port.Object(code, {"f": 0}, [(8, port.J26, "user_malloc"),
                                         (24, port.J26, "movie_err")], {}, 0, {"f": len(code)})
        target = words(0x24070470, 0x3c060000, 0x0c040040, 0x2405000a,
                       0, 0, 0x08040080, 0x2406047c)
        result = analyze(obj, target, {"f": "0x100000"})
        self.assertEqual(result["operand_shifts"][0]["kind"], "source_line")
        changes = result["functions"][0]["changes"]
        self.assertEqual([c["line_call"] for c in changes], ["user_malloc", "movie_err"])
        # A later write to a3, including in the delay slot, kills the earlier argument.
        for offset in (4, 12):
            obj.text = code[:offset] + words(0x2407000a) + code[offset+4:]
            change = dict(kind="constant", offset="0x0", register=7, before=12, after=10)
            diff.mark_line_args(obj, 0, len(code), [change])
            self.assertNotIn("line_call", change)

    def test_address_arithmetic_excludes_stack_and_global_pointer(self):
        code = words(0x24840020, 0x24a50018, 0x27bdfff0, 0x27820020, *([0] * 12))
        target = words(0x24840010, 0x24a50008, 0x27bdffe0, 0x27820010, *([0] * 12))
        obj = port.Object(code, {"f": 0}, [], {}, 0, {"f": len(code)})
        group, = analyze(obj, target, {"f": "0x100000"})["operand_shifts"]
        self.assertEqual((group["kind"], group["delta"]), ("immediate", -16))
        self.assertEqual([s["offset"] for s in group["sites"]], ["0x0", "0x4"])

    def test_same_operand_with_distinct_release_values(self):
        obj = port.Object(words(0x8c820014, 0, 0, 0), {"run": 0}, [], {}, 0, {"run": 16})
        a = analyze(obj, words(0x8c820010, 0, 0, 0), {"run": "0x100000"})
        b = analyze(obj, words(0x8c820008, 0, 0, 0), {"run": "0x100000"})
        alias = dict(a, target="alias")
        self.assertFalse(diff.shared_changes([a, alias])["operand_variants"])
        summary = diff.shared_changes([a, dict(b, target="earlier", sha256="other"), alias])
        self.assertFalse(summary["shared"])
        self.assertEqual(summary["operand_variants"][0]["values"], [
            dict(after=8, delta=-12, releases=[["earlier"]]),
            dict(after=16, delta=-4, releases=[["trial", "alias"]])])

    def test_masked_call_disagrees_with_known_target(self):
        obj = port.Object(words(0x0c000000, 0), {"run": 0}, [(0, port.J26, "call")], {}, 0, {"run": 8})
        result = analyze(obj, words(0x0c040010, 0), dict(run="0x100000", call="0x100080"))
        self.assertEqual(result["categories"], {"masked_equal": 1})
        self.assertIn("call resolves", result["functions"][0]["reference_issue"])

    def test_two_unique_anchors_and_no_crossing_registered_ranges(self):
        code = words(*[0x24040000 + i for i in range(20)])
        block = code[:32] + words(0x2404ffc0) + code[36:]
        obj = port.Object(code, {"run": 0}, [], {}, 0, {"run": len(code)})
        result = analyze(obj, words(0) + block)
        row = result["functions"][0]
        self.assertEqual((row["start"], row["category"], row["evidence"]),
                         ("0x100004", "constant", "sequences"))
        self.assertEqual(row["changes"][0]["offset"], "0x20")
        self.assertEqual(analyze(obj, block * 2)["unassessed"], 1)
        self.assertEqual(analyze(obj, block, units={"other": dict(start="0x10000c", size="0x8")})["unassessed"], 1)
        self.assertEqual(analyze(obj, block, units={"other": dict(start="0x100000", size="0x50")})["unassessed"], 1)
        self.assertFalse(analyze(obj, block[:40], {"run": "0x100000"})["functions"])
        self.assertIsNone(diff.infer_start(code, {i: 0xffff for i in range(16, 80, 4)}, block))

    def test_offset_groups_require_distinct_functions(self):
        code = words(0x8c820014, 0, 0x03e00008, 0)
        block = words(0x8c820010, 0, 0x03e00008, 0)
        obj = port.Object(code * 2, {"a": 0, "b": 16}, [], {}, 0, {"a": 16, "b": 16})
        result = analyze(obj, block * 2, {"a": "0x100000", "b": "0x100010"})
        self.assertEqual(result["repeated_offsets"], [dict(unit="probe", delta=-4, functions=["a", "b"])])
        result["functions"][0]["reference_issue"] = "conflict"
        self.assertFalse(diff.repeated_offsets(result["functions"]))

    def test_shared_edits_require_distinct_elfs_and_complete_evidence(self):
        obj = port.Object(words(0x24040001, 0, 0, 0), {"f": 0}, [], {}, 0, {"f": 16})
        r = analyze(obj, words(0x24040002, 0, 0, 0), {"f": "0x100000"})
        alias = dict(r, target="same")
        other = dict(r, target="other", sha256="another")
        self.assertFalse(diff.shared_changes([r, alias])["shared"])
        matches = diff.shared_changes([r, other, alias])["shared"]
        self.assertEqual(matches[0]["releases"], [["trial", "same"], ["other"]])
        r["functions"][0]["changed_words"] += 1
        self.assertFalse(diff.shared_changes([r, other])["shared"])
