"""Cross-release callback discovery with synthetic tables and MIPS code."""
import json
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
import unittest
from unittest.mock import patch

from tools import port_callbacks as cb
from tools.port_functions import discover_functions
from tools.verify_target import CROSS, build


def words(*values):
    return struct.pack(f"<{len(values)}I", *values)


SOURCE = {"0x300000": ["first", None, "middle", "last"]}
ANCHORS = {"first": 0x100000, "last": 0x100040}
SLOTS = (0x100000, 0, 0x100020, 0x100040)


def reference(*slots):
    return {".text": (0x100000, bytes(80)), ".data": (0x200000, words(*slots)),
            ".reginfo": (0, bytes(24))}


class CallbackTest(unittest.TestCase):
    def test_extract_nulls_but_skip_padding_and_repeated_values(self):
        funcs = [("first", 16, 8), ("middle", 24, 8), ("last", 32, 8)]
        data = words(16, 0, 24, 32, 0, 0, 0, 0, 16, 16, 16, 7, 24, 32)
        self.assertEqual(cb.templates((0x300000, data), funcs), SOURCE)

    def test_join_only_verified_slots(self):
        probe = cb.CallbackTables(SOURCE, reference(*SLOTS))
        self.assertEqual(probe.hints(ANCHORS), {"middle": 0x100020})
        self.assertEqual(probe.resolved(ANCHORS), {})
        result = probe.resolved(dict(ANCHORS, middle=0x100020))
        self.assertEqual(result, {"0x200000": dict(pal="0x300000", first=0, count=4)})
        with self.assertRaisesRegex(ValueError, "disappeared"):
            probe.resolved(ANCHORS, result)

    def test_reject_changed_null_noncode_and_known_address(self):
        for null, addr in [(1, 0x100020), (0, 0x100021), (0, 0x200000), (0, 0x100040)]:
            probe = cb.CallbackTables(SOURCE, reference(0x100000, null, addr, 0x100040))
            self.assertFalse(probe.hints(ANCHORS))

    def test_reject_conflicting_claims_and_repeated_anchor(self):
        target = reference(*SLOTS, 0x100000, 0, 0x100010, 0x100040)
        self.assertFalse(cb.CallbackTables(SOURCE, target).hints(ANCHORS))
        source = {**SOURCE, "0x300010": ["first", None, "other", "last"]}
        self.assertFalse(cb.CallbackTables(source, reference(*SLOTS)).hints(ANCHORS))
        source = {"0x300000": ["first", "middle", "first"]}
        target = reference(0x100000, 0x100020, 0x100000)
        self.assertFalse(cb.CallbackTables(source, target).hints(ANCHORS))

    def test_invalid_slice_or_symbol(self):
        item = dict(pal="0x300000", first=0, count=4)
        for start, change in [("0x200001", {}), ("0x200000", {"first": -1}),
                              ("0x200000", {"count": 5})]:
            with self.assertRaisesRegex(ValueError, "range"):
                list(cb.table_entries({start: {**item, **change}}, SOURCE))
        bad = {"0x300000": ["first", "middle+4", None, "last"]}
        with self.assertRaisesRegex(ValueError, "symbol"):
            list(cb.table_entries({"0x200000": item}, bad))

    @unittest.skipUnless(all(shutil.which(CROSS + tool) for tool in ("as", "ld", "nm")),
                         "requires MIPS binutils")
    def test_link_short_callback_and_recheck_data(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            obj = root / "probe.o"
            asm = "".join(f"""
                .globl {name}
                .type {name},@function
                {name}:
                .word 0x03e00008, {value}
                .size {name}, .-{name}
            """ for value, name in enumerate(("first", "middle", "last"), 1))
            subprocess.run([CROSS + "as", "-EL", "-march=r5900", "-mabi=eabi", "-G0",
                            "-no-pad-sections", "-o", obj, "-"], text=True, check=True, input=asm)
            target = reference(*SLOTS)
            text = bytes(24).join(words(0x03e00008, n) for n in (1, 2, 3))
            target[".text"] = (0x100000, text)
            base = dict(units={}, symbols={name: hex(addr) for name, addr in ANCHORS.items()})
            objects = {"probe": obj}
            plain, _ = discover_functions(base, objects, {}, target)
            self.assertNotIn("middle", plain["functions"])
            probe = cb.CallbackTables(SOURCE, target)
            layout, skipped = discover_functions(base, objects, {}, target, probe)
            self.assertFalse(skipped)
            self.assertEqual(layout["functions"]["middle"]["start"], "0x100020")
            catalog = root / "catalog.json"
            catalog.write_text(json.dumps(SOURCE))
            with patch.object(cb, "CATALOG", catalog):
                checked, funcs = build("trial", layout, root, target, objects)
                self.assertEqual(set(funcs), {"first", "middle", "last"})
                self.assertEqual(checked[-1]["section"], ".data")
                self.assertEqual(checked[-1]["bytes"], 16)
                external = dict(plain, symbols={"middle": "0x100020"},
                                callback_tables=layout["callback_tables"])
                with self.assertRaisesRegex(ValueError, "Uncompiled callbacks"):
                    build("trial", external, root, target, objects)
                target[".data"] = reference(SLOTS[0], 1, *SLOTS[2:])[".data"]
                with self.assertRaisesRegex(ValueError, "mismatch"):
                    build("trial", layout, root, target, objects)
            target[".data"] = reference(*SLOTS)[".data"]
            target[".text"] = (0x100000, text[:36] + words(9) + text[40:])
            changed, _ = discover_functions(base, objects, {}, target, probe)
            self.assertNotIn("middle", changed["functions"])
            self.assertFalse(changed["callback_tables"])
