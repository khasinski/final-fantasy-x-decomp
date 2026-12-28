"""Path and object identity checks for the battle effect name map."""
from contextlib import redirect_stdout
from io import StringIO
from pathlib import Path
import unittest

from overlays.verify_overlays import OVERLAY_UNITS, unit_stem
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
        self.assertEqual(len(self.sources), 4101)
        self.assertEqual(len(self.effects), 586)
        pal = {line.split("|")[1].strip() for line in (names.ROOT / "docs/BATTLE_EFFECTS.md")
               .read_text().splitlines() if line.startswith("| 0")}
        self.assertEqual({r["old_folder"] for r in self.effects}, pal | {"jp_060", "jp_777"})
        for row in self.effects:
            old, new = row["old_folder"], row["new_folder"]
            if row["source"] in ("unknown", "unverified"):
                self.assertEqual(old, new)
            if row["layout"] != "virtual":
                folder = new if row["layout"] == "pilot" else old
                self.assertTrue((names.ROOT / "overlays/group11" / folder).is_dir(), folder)

    def test_source_paths(self):
        for row in self.sources:
            old, new = row["old_path"], row["new_path"]
            self.assertTrue((names.ROOT / names.current(row)).is_file(), old)
            if row["status"] == "pilot":
                self.assertFalse((names.ROOT / old).exists(), old)
            if int(row["effects"]) > 1:
                self.assertTrue(new.startswith("overlays/shared/"), new)
            self.assertEqual(Path(old).suffixes, Path(new).suffixes)
            self.assertNotIn("ovl_", Path(new).name)

    def test_qualified_stems(self):
        proposed = {names.current(r): r["new_path"] for r in self.sources}
        paths = {unit["src"] for unit in OVERLAY_UNITS}
        for group in (paths, {proposed[path] for path in paths}):
            identities = {unit_stem({"src": path}).casefold() for path in group}
            self.assertEqual(len(identities), len(paths))
        self.assertIn("shared__fire_burst", {unit_stem(u) for u in OVERLAY_UNITS})
        self.assertIn("09120_fire__init_scene", {unit_stem(u) for u in OVERLAY_UNITS})

    def test_lookup(self):
        with redirect_stdout(StringIO()) as out:
            self.assertTrue(names.lookup("ovl_09224_0c48.c", self.sources))
            self.assertTrue(names.lookup("shared/opus_start_script.inc.c", self.sources))
            self.assertTrue(names.lookup("09118", self.sources))
            self.assertFalse(names.lookup("not_a_source.c", self.sources))
        self.assertIn("09224_water_spurt/trail_and_impact.c", out.getvalue())
        self.assertIn("func_01B012B8_09065.inc.c", out.getvalue())
        self.assertIn("09118_blizzard", out.getvalue())
