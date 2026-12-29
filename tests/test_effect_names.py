"""Path and object identity checks for the battle effect name map."""
from contextlib import redirect_stdout
import csv
from io import StringIO
from pathlib import Path
import unittest
import xml.etree.ElementTree as ET

from overlays.verify_overlays import OVERLAY_UNITS, select_units, source_index, unit_stem
from tools import effect_names as names


class EffectNames(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.sources = list(names.rows("overlay_sources.tsv"))
        cls.effects = list(names.rows("effect_names.tsv"))

    def test_inventory(self):
        for rows, keys in [(self.sources, ("old_path", "new_path")),
                           (self.effects, ("effect", "old_folder", "new_folder"))]:
            for key in keys:
                self.assertEqual(len({r[key].casefold() for r in rows}), len(rows))
            for row in rows:
                self.assertIn(row["basis"], ("original", "family", "descriptive"))
                self.assertIn(row["confidence"], ("high", "medium", "low"))
                self.assertTrue(row["evidence"])
        self.assertEqual(len(self.sources), 4110)
        self.assertEqual(len(self.effects), 586)
        pal = {line.split("|")[1].strip() for line in (names.ROOT / "docs/BATTLE_EFFECTS.md")
               .read_text().splitlines() if line.startswith("| 0")}
        self.assertEqual({r["old_folder"] for r in self.effects}, pal | {"jp_060", "jp_777"})
        for row in self.effects:
            old, new = row["old_folder"], row["new_folder"]
            if row["source"] in ("unknown", "unverified"):
                self.assertEqual(old, new)
            self.assertIn(row["layout"], ("pilot", "directory", "virtual"))
        actual = {p.name for p in (names.ROOT / "overlays/group11").iterdir()
                  if p.is_dir() and not p.name.startswith(".")}
        self.assertEqual(actual, {r["new_folder"] for r in self.effects if r["layout"] != "virtual"})

    def test_code_map_uses_pal_names(self):
        svg = ET.parse(names.ROOT / "docs/codemap.svg")
        labels = [e.text.split(" | ")[1] for e in svg.findall(".//{*}title")
                  if e.text and e.text.startswith("PAL effect ")]
        self.assertCountEqual(labels, [row["new_folder"] for row in self.effects
                                       if row["old_folder"].isdigit()])

    def test_source_paths(self):
        aliases = {}
        for row in self.sources:
            old, new = row["old_path"], row["new_path"]
            removed = row["status"] == "removed"
            self.assertEqual((names.ROOT / names.current(row)).is_file(), not removed, new)
            self.assertEqual(removed, row["instances"] == "0", new)
            self.assertIn(row["status"], ("pilot", "renamed", "keep", "removed"))
            self.assertEqual(row["status"] == "keep", old == new)
            if old != new:
                self.assertFalse((names.ROOT / old).exists(), old)
            if int(row["effects"]) > 1:
                self.assertTrue(new.startswith(("overlays/shared/", "overlays/group11/", "overlays/families/")), new)
            if new.startswith("overlays/shared/"):
                self.assertGreaterEqual(len(Path(new).parts), 4, new)
                self.assertNotEqual(row["effects"], "1", new)
            if new.startswith("overlays/families/"):
                self.assertGreater(int(row["effects"]), 1, new)
            self.assertEqual(Path(old).suffixes, Path(new).suffixes)
            self.assertNotIn("ovl_", Path(new).name)
            for path in names.source_names(row):
                self.assertEqual(aliases.setdefault(path.casefold(), new), new)

    def test_evidence_lists(self):
        def table(name):
            with (names.ROOT / "docs" / name).open(encoding="utf-8") as file:
                return list(csv.DictReader(file, delimiter="\t", quoting=csv.QUOTE_NONE))

        self.assertEqual(sum(r["status"] == "removed" for r in self.sources), 237)
        review = table("overlay-name-review.tsv")
        paths = {r["path"]: r["confidence"] for r in review}
        self.assertEqual(len(paths), len(review))
        self.assertGreaterEqual(sum(c == "high" for c in paths.values()), 200)
        self.assertEqual({p for p, c in paths.items() if c == "medium"},
                         {r["new_path"] for r in self.sources if r["confidence"] == "medium"})
        pal = {r["effect"]: r for r in self.effects if r["old_folder"].isdigit()}
        probes = table("overlay-probes.tsv")
        self.assertEqual(len({r["effect"] for r in probes}), 63)
        for r in probes:
            row = pal[r["effect"]]
            for key in ("container", "new_folder", "confidence"):
                self.assertEqual(row[key], r[key])

    def test_qualified_stems(self):
        paths = {unit["src"] for unit in OVERLAY_UNITS}
        self.assertTrue(paths <= {names.current(r) for r in self.sources})
        self.assertEqual(len({unit_stem(u).casefold() for u in OVERLAY_UNITS}), len(paths))
        self.assertIn("09120_fire__fire_burst", {unit_stem(u) for u in OVERLAY_UNITS})
        self.assertIn("09120_fire__effect_init", {unit_stem(u) for u in OVERLAY_UNITS})

    def test_nested_names_and_collisions(self):
        a = dict(src="overlays/shared/ego/task/tick.c")
        b = dict(src="overlays/shared/task/tick.c")
        self.assertEqual(unit_stem(a), "shared__ego__task__tick")
        self.assertEqual(select_units([a, b, a], [unit_stem(a)]), [a, a])
        self.assertEqual(select_units([a, b], [b["src"]]), [b])
        with self.assertRaisesRegex(ValueError, "Ambiguous"):
            select_units([a, b], ["tick"])
        with self.assertRaisesRegex(ValueError, "Unknown"):
            select_units([a, b], ["missing"])
        with self.assertRaisesRegex(ValueError, "Duplicate"):
            source_index([a, dict(src="overlays/shared/ego__task/tick.c")])

    def test_lookup(self):
        pilot = next(r for r in self.sources if r["new_path"].endswith("/09120_fire/effect_init.c"))
        with redirect_stdout(StringIO()) as out:
            self.assertTrue(pilot["previous_path"])
            self.assertTrue(names.lookup(pilot["previous_path"], self.sources))
            self.assertTrue(names.lookup("ovl_09224_0c48.c", self.sources))
            self.assertTrue(names.lookup("shared/script/opus/script_start.inc.c", self.sources))
            self.assertTrue(names.lookup("09118", self.sources))
            self.assertTrue(names.lookup("overlays/types/submesh_header.h", self.sources))
            self.assertFalse(names.lookup("not_a_source.c", self.sources))
        self.assertIn("09224_water_spurt/trail_and_impact.c", out.getvalue())
        self.assertIn("func_01B012B8_09065.inc.c", out.getvalue())
        self.assertIn("09118_blizzard", out.getvalue())
        self.assertIn("submesh_header.h (removed)", out.getvalue())
        self.assertIn(pilot["new_path"], out.getvalue())
