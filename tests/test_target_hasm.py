"""Verify policy assembly using only small synthetic programs and the registered maps."""
import json
import struct
import unittest

from tools import target_hasm as asm
from tools.port_units import Object, J26


class PolicyAssemblyTest(unittest.TestCase):
    def test_demo_disc_library_boundary(self):
        parts = [(0x100000, b"launcher", "game/tk/demo_disc"),
                 (0x100010, b"graph", "sdk/libgraph/libgraph_2E9828")]
        self.assertEqual(asm.build_text(parts), b"launcher" + bytes(8) + b"graph")
        with self.assertRaisesRegex(ValueError, "unexpected"):
            asm.build_text([parts[0], (0x100018, *parts[1][1:])])

    def test_full_text_uses_linked_sections_and_archive_alignment(self):
        progress = {"ranges": [
            dict(unit="first", section=".text", start="0x100000", bytes=4),
            dict(unit="first", section=".rodata"),
            dict(unit="game/yi/yiDebugText", section=".text", start="0x100100", bytes=4),
        ]}
        linked = {".part0": (0x100000, b"code"), ".part1": (0x500000, b"data"),
                  ".part2": (0x100100, b"font")}
        parts = list(asm.linked_text(progress, linked))
        parts.append((0x100008, b"asm!", "loop"))
        self.assertEqual(asm.build_text(parts), b"code" + bytes(4) + b"asm!" + bytes(244) + b"font")
        with self.assertRaisesRegex(ValueError, "missing or shifted"):
            list(asm.linked_text(progress, {".part0": linked[".part0"]}))
        with self.assertRaisesRegex(ValueError, "unexpected"):
            asm.build_text([(0x100000, b"code", "first"), (0x100010, b"next", "other")])

    def test_text_gaps_include_edges_and_keep_zeros_unverified(self):
        text = (0x1000, bytes(8) + b"code" + bytes(12))
        ranges = [(0x100c, 0x1014, "asm"), (0x1004, 0x1008, "C")]
        self.assertEqual(asm.text_gaps(text, ranges), [
            dict(start="0x1000", bytes=4, all_zero=True),
            dict(start="0x1008", bytes=4, all_zero=False),
            dict(start="0x1014", bytes=4, all_zero=True),
        ])
        with self.assertRaisesRegex(ValueError, "invalid"):
            asm.text_gaps(text, [(0x1014, 0x101c, "outside")])

    def test_registered_groups(self):
        names = asm.sources()
        expected = names.keys() - set(asm.SCHEDULER[1:])
        self.assertTrue(set(asm.SCHEDULER) <= names.keys())
        for key, spec in asm.REGISTRY.items():
            if "elf_sha256" in spec:
                path = asm.LAYOUTS / (spec.get("layout", key) + ".json")
                self.assertEqual(json.loads(path.read_text())["starts"].keys(), expected, key)

    def test_fixed_placements_and_relocations(self):
        obj = Object(struct.pack("<II", 0x0c000000, 0), {"call": 0}, [(0, J26, "other")], {}, 0)
        ref = {".text": (0x1000, struct.pack("<II", 0x0c000800, 0))}
        layout = {"starts": {"call": "0x1000"}, "symbols": {"other": "0x2000"}}
        args = ({"call": obj}, ref, layout)
        self.assertEqual(asm.verify(*args, {}, []), dict(functions={"call": "0x1000"}, checked_bytes=8))
        with self.assertRaisesRegex(ValueError, "overlapping"):
            asm.verify(*args, {}, [(0x1004, 0x1008, "existing")])
        with self.assertRaisesRegex(ValueError, "conflicting external"):
            asm.verify(*args, {"other": 0x3000}, [])
        with self.assertRaisesRegex(ValueError, "conflicting EE address"):
            asm.verify(*args, {"call": 0x1004}, [])
        layout["symbols"]["other"] = "0x3000"
        with self.assertRaisesRegex(ValueError, "assembly mismatch"):
            asm.verify(*args, {}, [])

    def test_jp_decoder_delay_slot(self):
        loop = "loop:\nlbu $2, 0($4)\nsb $2, 0($5)\naddiu $5, $5, 0x1\nbnez $15, loop\nnop\n"
        result = asm.schedule_jp("sa_meth01dec_split", loop)
        self.assertTrue(result.endswith("nop\nbnez $15, loop\naddiu $5, $5, 0x1\n"))
        with self.assertRaisesRegex(ValueError, "loop variants"):
            asm.schedule_jp("sa_meth01dec_split", result)

    def test_envelope_constants(self):
        values = struct.pack("<3f", 0.0039215684, 0.0001, 0.0001)
        ref = {".reginfo": (0, struct.pack("<20xI", 0x17c98)),
               ".lit4": (0x10000, bytes(0x140) + values)}
        self.assertEqual(asm.weight_literals(ref, "opm"), -0x7b58)
        with self.assertRaisesRegex(ValueError, "constants"):
            asm.weight_literals(ref, "pal")
        ref[".lit4"] = (0x10000, values[:-4] + bytes(4))
        with self.assertRaisesRegex(ValueError, "constants"):
            asm.weight_literals(ref, "pal")
