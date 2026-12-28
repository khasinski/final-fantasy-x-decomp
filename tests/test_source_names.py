"""Check resident filenames independently of the compiler and local discs."""
from pathlib import Path
import re
import unittest
import xml.etree.ElementTree as ET

from tools.mk_units import UNITS, render_units
from tools.relayout import STUDY, refresh
from tools.source_names import ROOT, active_names, build_evidence, lookup, names, renamed_units
from tools.targets import REGISTRY, inputs
from tools.verify_target import sections


class SourceNames(unittest.TestCase):
    def test_map_covers_address_units(self):
        mapped = list(names())
        starts = {line.split()[0]: int(line.split()[1], 0)
                  for line in (ROOT / "config/units.txt").read_text().splitlines()
                  if line.strip() and not line.startswith("#")}
        remaining = {p.relative_to(ROOT) for p in (ROOT / "src").rglob("*.c")
                     if re.search(r"_[0-9A-F]{6}$", p.stem)}
        self.assertEqual(len(mapped), 342)
        self.assertEqual(len({old for old, _, _ in mapped}), len(mapped))
        self.assertFalse(remaining)
        self.assertEqual(sum(a.parent != b.parent for a, b, _ in mapped), 22)
        for old, new, row in mapped:
            with self.subTest(path=old):
                self.assertIn(row["basis"], {"original", "family", "descriptive"})
                self.assertIn(row["confidence"], {"high", "medium", "low"})
                self.assertTrue(row["evidence"].strip())
                self.assertEqual(old.parts[:2], new.parts[:2])
                self.assertNotIn("newlib", old.parts)
                self.assertEqual(new.suffix, ".c")
                self.assertTrue((ROOT / new).is_file())
                self.assertFalse((ROOT / old).exists())
                unit = str(new.relative_to("src").with_suffix(""))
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

    def test_recover_paths_from_original_link_order(self):
        refresh(check=True)
        original = UNITS.read_text()
        old_units = {str(b.relative_to("src").with_suffix("")): str(a.relative_to("src").with_suffix(""))
                     for a, b in active_names().items()}
        rows = []
        for line in original.splitlines():
            unit, tab, rest = line.partition("\t")
            rows.append(old_units.get(unit, unit) + tab + rest)
        self.assertEqual(render_units("\n".join(rows)), original)

    def test_lookup_and_reports(self):
        units = list(renamed_units())
        self.assertEqual(len(units), 342)
        svg = ET.parse(ROOT / "docs/codemap.svg")
        titles = {e.text.split(" | ")[-1] for e in svg.iter("{http://www.w3.org/2000/svg}title")}
        evidence = set(re.findall(r"source:([\w/]+)", STUDY.read_text()))
        for old, new in active_names().items():
            addr = int(old.stem.rsplit("_", 1)[1], 16)
            for query in (str(old), old.stem.lower(), new.name, f"0x{addr:08x}"):
                self.assertEqual(lookup(query)[:2], (old, new))
            unit = str(new.relative_to("src").with_suffix(""))
            if addr >= 0x100108:  # The TU study starts after the graphics stub.
                self.assertIn(unit, evidence)
            self.assertIn("source:" + unit, build_evidence(units, addr - 1, addr + 1))
            self.assertIn(str(new), titles)
        old_header, new_header, _ = lookup("sa_lz_c.h")
        self.assertFalse((ROOT / old_header).exists())
        self.assertTrue((ROOT / new_header).is_file())

    def test_sa_command_ranges(self):
        ranges = [set(range(0x3000, 0x3078)) - {0x302a, 0x3057}, set(range(0x308b, 0x30ac)),
                  set(range(0x30ac, 0x30cc)), set(range(0x30cc, 0x30eb)),
                  set(range(0x30ff, 0x310a)) | {0x311f, 0x3120}]
        for i, expected in enumerate(ranges, 1):
            text = (ROOT / f"src/game/sa/sa_menu_cmd{i}.c").read_text()
            ids = re.findall(r"MsGetSaveCommand\(chr, (0x[0-9A-Fa-f]+)\)", text)
            self.assertCountEqual([int(n, 16) for n in ids], expected)

    def test_inferred_range_can_cross_a_build_boundary(self):
        units = [(10, 20, "left"), (20, 30, "right")]
        self.assertEqual(build_evidence(units, 15, 25), "source:left, source:right")
        self.assertEqual(build_evidence(units, 20, 25), "source:right")
        self.assertEqual(build_evidence(units, 30, 40), "")

    def test_build_inputs_use_current_paths(self):
        config = ROOT / "config"
        retired = {o.stem.casefold() for o in active_names()}
        paths = [config / n for n in ("units.txt", "SCES_504.90.yaml", "SCES_504.90.link.ld",
                 "c_data.tsv", "c_rodata.json", "c_lit4.json", "cflags.txt", "rodata_layout.txt",
                 "names_applied.tsv", "names_data.tsv", "names_map.tsv")]
        for path in [*paths, *(config / "targets").glob("*.json")]:
            stems = set(re.findall(r"\b\w+_[12][0-9a-f]{5}\b", path.read_text().casefold()))
            self.assertFalse(stems & retired, f"{path.name} still uses {stems & retired}")

    def test_original_names_in_retail_diagnostics(self):
        files = [ROOT / inputs(key, spec)[0] for key, spec in REGISTRY.items() if "elf_sha256" in spec]
        if not all(p.is_file() for p in files):
            self.skipTest("requires all ten reference executables")
        strings = set()
        for path in files:
            # Two names in PAL follow non-string bytes without a leading NUL.
            data = sections(path.read_bytes())[".rodata"][1]
            strings.update(name.decode() for name in re.findall(rb"([\w.-]+\.a?c)\0", data))
        self.assertEqual(len(strings), 60)
        self.assertEqual(strings - {p.name for p in (ROOT / "src").rglob("*.c")},
                         {"chevent.ac", "moviefunc.ac", "sugi.c", "albhed.c", "tkdbg.c"})
        for _, new, row in names():
            if row["basis"] == "original":
                self.assertIn(new.name, strings)
