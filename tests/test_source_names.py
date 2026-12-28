"""Check resident filenames independently of the compiler and local discs."""
from pathlib import Path
import re
import unittest
import xml.etree.ElementTree as ET

from tools.source_names import ROOT, active_names, build_evidence, lookup, names, renamed_units


class SourceNames(unittest.TestCase):
    def test_map_covers_address_units(self):
        mapped = list(names())
        applied = active_names()
        starts = {line.split()[0]: int(line.split()[1], 0)
                  for line in (ROOT / "config/units.txt").read_text().splitlines()
                  if line.strip() and not line.startswith("#")}
        remaining = {p.relative_to(ROOT) for p in (ROOT / "src").rglob("*.c")
                     if re.search(r"_[0-9A-F]{6}$", p.stem)}
        self.assertEqual(len(mapped), 342)
        self.assertEqual(len({old for old, _, _ in mapped}), len(mapped))
        self.assertEqual({old for old, _, _ in mapped}, remaining | applied.keys())
        for old, new, row in mapped:
            with self.subTest(path=old):
                self.assertIn(row["basis"], {"original", "family", "descriptive"})
                self.assertIn(row["confidence"], {"high", "medium", "low"})
                self.assertTrue(row["evidence"].strip())
                self.assertEqual(old.parent, new.parent)
                self.assertNotIn("newlib", old.parts)
                self.assertEqual(new.suffix, ".c")
                current = applied.get(old, old)
                self.assertTrue((ROOT / current).is_file())
                self.assertEqual((ROOT / old).exists(), current == old)
                unit = str(current.relative_to("src").with_suffix(""))
                self.assertEqual(starts[unit], int(old.stem.rsplit("_", 1)[1], 16))

    def test_unique_stems_even_on_case_insensitive_volumes(self):
        # A C object and a split assembly directory both use the unit stem.
        used = {}
        for directory in ("src", "overlays", "iop", "vu"):
            for path in (ROOT / directory).rglob("*"):
                if path.suffix.lower() in {".c", ".s", ".asm", ".vsm"}:
                    used.setdefault(path.stem.casefold(), set()).add(path.relative_to(ROOT))
        seen = set()
        for old, new, _ in names():
            stem = new.stem.casefold()
            self.assertNotIn(stem, seen)
            self.assertFalse(used.get(stem, set()) - {old, new}, new)
            seen.add(stem)

    def test_pilot_lookup_and_reports(self):
        units = list(renamed_units())
        pilot = Path("src/game/menu/tk")
        mapped = {old: new for old, new, _ in names() if old.parent == pilot}
        self.assertEqual(len(mapped), 24)
        self.assertEqual(mapped, {a: b for a, b in active_names().items() if a.parent == pilot})
        svg = ET.parse(ROOT / "docs/codemap.svg")
        titles = {e.text.split(" | ")[-1] for e in svg.iter("{http://www.w3.org/2000/svg}title")}
        evidence = (ROOT / "config/tu_map.tsv").read_text()
        for old, new in mapped.items():
            addr = int(old.stem.rsplit("_", 1)[1], 16)
            for query in (str(old), old.stem.lower(), new.name, f"0x{addr:08x}"):
                self.assertEqual(lookup(query)[:2], (old, new))
            label = "source:" + str(new.relative_to("src").with_suffix(""))
            self.assertIn(label, evidence)
            self.assertIn(label, build_evidence(units, addr - 1, addr + 1))
            self.assertIn(str(new), titles)

    def test_inferred_range_can_cross_a_build_boundary(self):
        units = [(10, 20, "left"), (20, 30, "right")]
        self.assertEqual(build_evidence(units, 15, 25), "source:left, source:right")
        self.assertEqual(build_evidence(units, 20, 25), "source:right")
        self.assertEqual(build_evidence(units, 30, 40), "")
