"""Source layout checks that don't depend on disc images or a MIPS toolchain."""
import json
import struct
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

from iop import port_sound as port
from tools.port_units import Object, J26
from tools.targets import REGISTRY


class SoundLayouts(unittest.TestCase):
    def test_registered_drivers(self):
        names = {u["name"] for u in port.sound.load_units()}
        covered = {REGISTRY["pal"]["sound_sha256"]}
        for path in port.LAYOUTS.glob("*.json"):
            layout = json.loads(path.read_text())
            self.assertNotIn(layout["sha256"], covered)
            covered.add(layout["sha256"])
            self.assertGreater(layout["code_bytes"], 0)
            self.assertLessEqual(layout["units"].keys(), names)
            self.assertLessEqual(set(layout["stdio"]), layout["units"].keys())
            starts = [int(a, 0) for a in layout["units"].values()]
            self.assertEqual(len(set(starts)), len(starts))
            self.assertTrue(all(a >= 0 and a % 4 == 0 for a in starts))
            self.assertFalse(any(s.startswith("imp_") for s in layout["symbols"]))
        self.assertEqual(covered, {t["sound_sha256"] for t in REGISTRY.values() if "sound_sha256" in t})

    def test_call_requires_matching_opcode_relocation_and_import(self):
        def code(op):
            return struct.pack("<III", op, 0, 0x03e00008)

        obj = Object(code(0x0c000000), {"start": 0}, [(0, J26, "imp_sysmem_14")], {}, 0)
        unit = dict(name="test", text_start=0)
        irx = SimpleNamespace(code_end=12, raw=b"", import_stubs=[dict(name="imp_stdio_4", addr=16)])

        def find(op, relocs):
            irx.text = code(op)
            irx.rel_text = relocs
            with patch.object(port, "read_object", return_value=obj):
                return port.discover(irx, [unit], {"test": Mock()})

        layout = find(0x0c000004, [(0, J26)])
        self.assertEqual(layout["stdio"], ["test"])
        self.assertEqual(layout["units"], {"test": "0x0"})
        self.assertEqual(layout["symbols"], {})
        self.assertFalse(find(0x08000004, [(0, J26)])["units"])
        self.assertFalse(find(0x0c000004, [])["units"])
        self.assertFalse(find(0x0c000008, [(0, J26)])["units"])

    def test_japanese_code_and_direct_transfer_calls(self):
        layout = json.loads((port.LAYOUTS / "136.json").read_text())
        self.assertEqual(len(layout["units"]), 181)
        self.assertEqual(layout["code_bytes"], 85864)
        functions = {s for s in layout["symbols"] if s.startswith("func_")}
        self.assertEqual(functions, set(port.JP_TRANSFER_IMPORTS))
        for symbol in functions:
            address = int(layout["symbols"][symbol], 0)
            self.assertTrue(85936 <= address < 86784)

    def test_alignment_and_unverified_gaps(self):
        def check(gap, end=b"stub"):
            addr = 12 + len(gap)
            text = b"a" * 12 + gap + end
            linked = {"u": (0, b"a" * 12), "sdk": (addr, b"stub")}
            ranges = [("u", "unit", 0, 12), ("sdk", "imports", addr, 4)]
            return port.compare_ranges(text, linked, ranges)

        self.assertTrue(check(bytes(4)))
        self.assertFalse(check(bytes(20)))
        with self.assertRaisesRegex(ValueError, "padding mismatch"):
            check(b"code")
        with self.assertRaisesRegex(ValueError, "imports"):
            check(bytes(20), b"oops")

    def test_similar_wrappers_require_known_callee(self):
        def call(addr):
            return struct.pack("<III", 0x0c000000 | (addr >> 2), 0, 0x03e00008)

        body = struct.pack("<III", 0x24020001, 0x03e00008, 0)
        text = call(36) + call(24) + body
        irx = SimpleNamespace(text=text, raw=text, code_end=len(text), import_stubs=[],
                              rel_text=[(0, J26), (12, J26)])
        wrapper = Object(call(0), {"wrapper": 0}, [(0, J26, "callee")], {}, 0)
        callee = Object(body, {"callee": 0}, [], {}, 0)
        units = [dict(name="wrapper", text_start=0), dict(name="callee", text_start=12)]
        files = {unit["name"]: Mock() for unit in units}
        with patch.object(port, "read_object", side_effect=[wrapper, wrapper, callee]):
            self.assertEqual(port.discover(irx, units[:1], files)["units"], {})
            self.assertEqual(port.discover(irx, units, files)["units"],
                             {"wrapper": "0xc", "callee": "0x18"})


if __name__ == "__main__":
    unittest.main()
