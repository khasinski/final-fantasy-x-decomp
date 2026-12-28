"""Check the PAL Opus tables against the local split and actual link artifacts."""
from pathlib import Path
import re
import struct
import unittest

from tools.shift_pal import SHIFTS, displacement
from tools.status_sections import symbols
from tools.targets import REGISTRY, inputs
from tools.verify_target import sections

OBJ = Path("build/src/game/op/opus_294CD8.c.o")
MAP = Path("build/SCES_504.90.map")
RETAIL = inputs("pal", REGISTRY["pal"])[0]
START = 0x373118
SIZE = 0x430


def slots(path, address):
    base, data = sections(path.read_bytes())[".data"]
    return struct.unpack_from("<268I", data, address - base)


class OpusTables(unittest.TestCase):
    def test_ownership(self):
        rows = [line.split() for line in Path("config/c_data.tsv").read_text().splitlines()
                if line.strip() and not line.startswith("#")]
        self.assertIn(["game/op/opus_294CD8", ".data", hex(START), hex(SIZE)], rows)
        script = Path("config/SCES_504.90.link.ld").read_text()
        self.assertIn(f". = {START:#x} - 0x300500;\n        {OBJ}(.data)", script)
        self.assertIn(f". = {START + SIZE:#x} - 0x300500;", script)

    @unittest.skipUnless(RETAIL.exists() and OBJ.exists() and MAP.exists(), "requires make")
    def test_pal_object_and_relocations(self):
        obj = OBJ.read_bytes()
        parts = sections(obj)
        self.assertEqual(len(parts[".data"][1]), SIZE)
        self.assertFalse(parts.get(".sdata", (0, b""))[1])
        layout = {name: (addr, size) for name, addr, size, *_ in symbols(obj)}
        self.assertEqual(layout["g_OpusCommandHandlerTable"], (0, 0x400))
        self.assertEqual(layout["jtbl_00373518"], (0x400, 0x30))
        self.assertRegex(MAP.read_text(), rf"(?m)^ \.data\s+0x0*{START:x}\s+{SIZE:#x} {re.escape(str(OBJ))}$")
        original = slots(RETAIL, START)
        self.assertEqual(slots(Path("build/SCES_504.90.elf"), START), original)
        self.assertEqual(sum(map(bool, original[:256])), 137)
        self.assertEqual(sum(map(bool, original[256:])), 10)
        rels = struct.iter_unpack("<II", parts[".rel.data"][1])
        self.assertCountEqual([(offset, info & 255) for offset, info in rels],
                              [(4 * i, 2) for i, pointer in enumerate(original) if pointer])

    @unittest.skipUnless(RETAIL.exists() and Path("build/shift/shifted.packed.elf").exists(),
                         "requires make shift-pal")
    def test_shifted_pointers_and_nulls(self):
        original = slots(RETAIL, START)
        for variant, growth in SHIFTS.items():
            with self.subTest(variant=variant):
                image = Path(f"build/shift/{variant}.packed.elf")
                moved = slots(image, START + displacement(START, growth))
                self.assertEqual(moved, tuple(p + displacement(p, growth) if p else 0 for p in original))
