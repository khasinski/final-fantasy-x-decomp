"""Check PAL C data against the local original, pointer inventory and shifted links."""
import csv
import io
from pathlib import Path
import re
import struct
import unittest

from tools.pal_data_report import report
from tools.pal_fields import fields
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


def placements():
    for line in Path("config/c_data.tsv").read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            unit, section, address, size, *aliases = line.split()
            yield Path(f"build/src/{unit}.c.o"), section, int(address, 0), int(size, 0), aliases


class OwnedData(unittest.TestCase):
    def test_published_inventory(self):
        targets = [k for k, s in REGISTRY.items() if "elf_sha256" in s and k != "pal"]
        with Path("docs/pal_c_data.tsv").open() as stream:
            rows = list(csv.DictReader(stream, delimiter="\t"))
        self.assertEqual(len(rows), len({r["symbol"] for r in rows}))
        ranges = {a: size for _, _, a, size, _ in placements()}
        for row in rows:
            addr, size = int(row["PAL"], 0), int(row["bytes"])
            self.assertGreater(size, 0)
            self.assertGreaterEqual(int(row["pointers"]), 0)
            self.assertLessEqual(4 * int(row["pointers"]), size)
            self.assertGreaterEqual(int(row["nonzero_bytes"]), 0)
            self.assertLessEqual(int(row["nonzero_bytes"]), size)
            for key in targets:
                self.assertRegex(row[key], r"^[1-9]\d*[LGPRIZM-]( [1-9]\d*[LGPRIZM-])*$")
                self.assertEqual(sum(int(v[:-1]) for v in row[key].split()), size, (row["symbol"], key))
            remaining = ranges.pop(addr) - size
            self.assertGreaterEqual(remaining, 0)
            if remaining:
                ranges[addr + size] = remaining
        self.assertFalse(ranges)

    @unittest.skipUnless(MAP.exists() and all(Path("build/targets", k, "ee.elf").exists()
                         for k, s in REGISTRY.items() if "elf_sha256" in s), "requires all EE images")
    def test_regional_inventory(self):
        stream = io.StringIO()
        report(stream)
        self.assertEqual(stream.getvalue(), Path("docs/pal_c_data.tsv").read_text())

    def test_exact_ranges(self):
        script = Path("config/SCES_504.90.link.ld").read_text()
        end = 0x300500
        for obj, section, addr, size, aliases in placements():
            with self.subTest(section=section):
                self.assertGreaterEqual(addr, end)
                self.assertGreater(size, 0)
                end = addr + size
                self.assertLessEqual(end, 0x568e9c)
                self.assertIn(f". = {addr:#x} - 0x300500;", script)
                self.assertIn(f'{obj}({section})\n        ASSERT(. == ADDR(.data) + {end - 0x300500:#x},', script)

    @unittest.skipUnless(RETAIL.exists() and MAP.exists(), "requires make")
    def test_owned_inputs(self):
        elf = Path("build/SCES_504.90.elf").read_bytes()
        addresses = {n: a for n, a, *_ in symbols(elf)}
        actual = sections(elf)[".data"]
        base, original = sections(RETAIL.read_bytes())[".data"]
        self.assertEqual(actual[0], base)
        link_map = MAP.read_text()
        for path, section, addr, size, aliases in placements():
            with self.subTest(section=section):
                obj = sections(path.read_bytes())
                self.assertEqual(len(obj[section][1]), size)
                pattern = rf"(?m)^ {re.escape(section)}\s+0x0*{addr:x}\s+{size:#x} {re.escape(str(path))}$"
                self.assertRegex(link_map, pattern)
                for alias in aliases:
                    name, offset = alias.split("=")
                    self.assertEqual(addresses[name], addr + int(offset, 0))
                off = addr - base
                self.assertEqual(actual[1][off:off+size], original[off:off+size])
                relocs = struct.iter_unpack("<II", obj.get(".rel" + section, (0, b""))[1])
                self.assertCountEqual([(addr + offset, info & 255) for offset, info in relocs],
                                      [(p, 2) for p in fields() if addr <= p < addr + size])

    @unittest.skipUnless(RETAIL.exists() and Path("build/shift/shifted.packed.elf").exists(),
                         "requires make shift-pal")
    def test_shifted_inputs(self):
        base, original = sections(RETAIL.read_bytes())[".data"]
        for variant, growth in SHIFTS.items():
            image = Path(f"build/shift/{variant}.packed.elf")
            moved_base, moved = sections(image.read_bytes())[".data"]
            for _, section, addr, size, _ in placements():
                with self.subTest(variant=variant, section=section):
                    expected = bytearray(original[addr-base:addr-base+size])
                    for site in fields():
                        if addr <= site < addr + size:
                            value, = struct.unpack_from("<I", expected, site - addr)
                            struct.pack_into("<I", expected, site - addr, value + displacement(value, growth))
                    start = addr + displacement(addr, growth) - moved_base
                    self.assertEqual(moved[start:start+size], expected)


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
