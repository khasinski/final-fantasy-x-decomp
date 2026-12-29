"""Release overlay checks on synthetic inputs, without disc files."""
from io import BytesIO
import json
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
import unittest
from unittest.mock import patch
from zipfile import ZipFile

from tools import overlay_disc as disc
from tools import overlay_targets as ov
from tools.port_units import HI16, LO16, J26, R32
from tools.targets import REGISTRY


def words(*args):
    return struct.pack(f"<{len(args)}I", *args)


def version(key, effect, stem):
    return ov.variant(key, effect, ov.OVERLAY_UNITS[ov.SOURCE_INDEX[stem]])


class OverlayInputs(unittest.TestCase):
    def test_demo_sector_origin_and_missing_slot(self):
        image = bytearray(80 * 2048)
        records = {"/FFXDEMO/" + name: dict(lba=lba, size=size) for name, lba, size in [
            ("FFXDEMO.BIN", 70, 8192), ("CDROM.MDG", 1, 131072), ("CDROM.FID", 65, 130)
        ]}
        struct.pack_into("<5I", image, 2048, 201, 202, 203 | 0x800000, 204 | 0x400000, 205)
        struct.pack_into("<hh", image, 65 * 2048 + 0x11 * 2, 1, 4)
        header = words(*([ov.BASE + 128] * 16))
        image[71 * 2048:71 * 2048 + 64] = header
        image[73 * 2048:73 * 2048 + 69] = b"\0" + words(64) + header
        stream = BytesIO(image)
        args = disc.tables(stream, records)
        self.assertEqual(args[-1], -131)
        self.assertEqual(list(disc.effects(stream, *args)), [(0, header + bytes(1984)), (2, header)])
        image[73 * 2048] = 2
        image[73 * 2048 + 5] = 0
        with self.assertRaisesRegex(ValueError, "compressed"):
            list(disc.effects(BytesIO(image), *args))

    def test_bundle_includes_effect_numbers_and_checks_order(self):
        body = bytes(64)
        self.assertNotEqual(disc.bundle_digest([(1, body)]), disc.bundle_digest([(2, body)]))
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "bundle.zip"
            with ZipFile(path, "w") as archive:
                archive.writestr("3.bin", body)
                archive.writestr("1.bin", body)
            with self.assertRaisesRegex(ValueError, "Invalid group"):
                list(disc.read_bundle(path))

    def test_all_identified_discs_have_pinned_layouts(self):
        paths = {ov.layout_path(k, s) for k, s in REGISTRY.items() if "elf_sha256" in s}
        self.assertEqual(paths, set(ov.LAYOUTS.glob("*.json")))
        for path in paths:
            layout = json.loads(path.read_bytes())
            self.assertRegex(layout["sha256"], "^[0-9a-f]{64}$")
            pinned = layout["expected"]
            self.assertRegex(pinned["ranges_sha256"], "^[0-9a-f]{64}$")
            for actual, total in [("matched", "functions"), ("matched_bytes", "code_bytes"),
                                  ("complete", "containers")]:
                self.assertEqual(pinned[actual], pinned[total])


class OverlayLink(unittest.TestCase):
    def test_interpolation_requires_both_anchors_to_agree(self):
        a = ov.BASE + 128
        positions = {a: a + 8, a + 80: a + 88}
        anchors = sorted(positions)
        self.assertEqual(ov.anchored_offset(a, anchors, positions), 136)
        self.assertEqual(ov.anchored_offset(a + 16, anchors, positions), 152)
        self.assertIsNone(ov.anchored_offset(a - 8, anchors, positions))
        self.assertIsNone(ov.anchored_offset(a + 100, anchors, positions))
        positions[a + 80] += 8
        self.assertIsNone(ov.anchored_offset(a + 16, anchors, positions))

    def test_new_literal_requires_a_fixed_release_location(self):
        obj = ov.Object(words(0x03e00008, 0), {}, [], {".rodata": (words(42), [])}, 0)
        unit = ov.Placement("diagnostic.c", obj, 64, {".rodata": ".rodata@64"})
        item = {"moves": {}, "units": [[0, 0]]}
        body = bytes(64) + obj.text + words(42)
        with self.assertRaisesRegex(ValueError, "Unplaced section"):
            ov.build_effect([unit], item, {}, body)
        item["moves"][".rodata@64"] = 72
        self.assertEqual(ov.build_effect([unit], item, {}, body), ([(64, 72)], 1))

    def test_equal_offsets_keep_manifest_order(self):
        # The saved layout uses indices into the ordered placements. A rename
        # must not swap two units that start at the same address.
        obj = ov.Object(words(0x03e00008, 0), {}, [], {}, 0)
        units = [
            dict(src=f"overlays/group11/{folder}/scene.c", containers=[ov.FIRST_PAL],
                 text_start=ov.BASE + start, text_end=ov.BASE + start + len(obj.text), syms={})
            for folder, start in [("third", 128), ("second", 64), ("first", 64)]
        ]
        with patch.object(ov, "RELEASE_UNITS", units), patch.object(ov, "load_funcs_txt", return_value={}), \
                patch.object(ov, "read_source", return_value=(obj, {})):
            group = ov.placements(Path("."))[0]
        self.assertEqual([p.src for p in group], [units[i]["src"] for i in (1, 2, 0)])

    def test_identical_basenames_keep_separate_variants(self):
        delta = {"src": "overlays/group11/09559_delta_attack/scene.c"}
        other = {"src": "overlays/group11/09744_extract_power/scene.c"}
        self.assertNotEqual(ov.unit_stem(delta), ov.unit_stem(other))
        self.assertEqual(ov.variant("jp-intl", 515, delta), "formation")
        self.assertEqual(ov.variant("jp-intl", 515, other), "")

    def test_library_selection_is_per_effect(self):
        ray = {"src": "overlays/shared/ego/math/trajectory_math.c"}
        pool = {"src": "overlays/shared/task/effect_list_pool.c"}
        self.assertEqual(ov.variant("jp", 178, ray), "")
        self.assertEqual(ov.variant("jp", 3, ray), "jpeffect")
        self.assertEqual(ov.variant("sep28", 691, pool), "")
        self.assertEqual(ov.variant("sep28", 9, pool), "pool")
        self.assertEqual(ov.variant("pal", 9, pool), "")

    def test_early_battle_and_title_libraries(self):
        for key in ("usa", "oct26", "sep28", "opm", "eudemo", "eubeta"):
            self.assertEqual(version(key, 565, "09609_wakka_reels__reel_spin"), "reels")
            self.assertEqual(version(key, 390, "09434_spiral_cut__afterimage"), "early")
            self.assertEqual(version(key, 662, "09706_title_logo_international__vram_swap"), "earlytitle")
            self.assertEqual(version(key, 662, "09706_title_logo_international__logo_start"), "title")
            self.assertEqual(version(key, 429, "shared__task__timed__timed_ready"), "")
        for key in ("pal", "intl", "jp-intl"):
            self.assertEqual(version(key, 565, "09609_wakka_reels__reel_spin"), "")
        self.assertEqual(version("jp", 9, "shared__character__cloth_reset"), "cloth")
        self.assertEqual(version("jp", 162, "shared__character__cloth_reset"), "")
        self.assertEqual(version("jp", 3, "shared__ego__math__matrix_multiply_o0"), "jpeffect")
        self.assertEqual(version("pal", 3, "shared__ego__math__matrix_multiply_o0"), "")

    def test_signed_carry_and_multiple_highs(self):
        raw = words(0x3c020000, 0x3c030000, 0x24420008, 0x0c000001, 12)
        rel = [(0, HI16, "v"), (4, HI16, "v"), (8, LO16, "v"),
               (12, J26, "call"), (16, R32, "v")]
        syms = {"v": 0x567ffc, "call": 0x123400}
        self.assertEqual(ov.relocate(raw, rel, syms),
                         words(0x3c020057, 0x3c030057, 0x24428004, 0x0c048d01, 0x568008))
        with self.assertRaisesRegex(ValueError, "Unpaired"):
            ov.relocate(raw, rel[:1], syms)
        with self.assertRaisesRegex(ValueError, "Overlapping"):
            ov.relocate(raw, rel * 2, syms)

    @unittest.skipUnless(shutil.which(ov.CROSS + "as") and shutil.which(ov.CROSS + "ld"),
                         "MIPS binutils required")
    def test_link_agrees_with_gnu_ld(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "unit.s").write_text("""
                .set noreorder
                .text
                lui $2,%hi(table+8)
                addiu $2,$2,%lo(table+8)
                jal helper
                nop
                .section .rodata
                .word table+12
                .word .text+4
            """)
            (root / "layout.ld").write_text("""
                helper = 0x123400;
                table = 0x567ffc;
                SECTIONS {
                    .text 0x01b00100 : { *(.text) }
                    .rodata 0x01b00300 : { *(.rodata) }
                }
            """)
            subprocess.run([ov.CROSS + "as", "-EL", "-o", "unit.o", "unit.s"], cwd=tmp, check=True)
            subprocess.run([ov.CROSS + "ld", "-EL", "-T", "layout.ld", "-o", "unit.elf", "unit.o"],
                           cwd=tmp, check=True)
            obj = ov.read_object((root / "unit.o").read_bytes(), partial=True)
            parts = ov.sections((root / "unit.elf").read_bytes())
            syms = {".text": ov.BASE + 256, ".rodata": ov.BASE + 768,
                    "table": 0x567ffc, "helper": 0x123400}
            self.assertEqual(list(ov.linked_parts(obj, syms)),
                             [(parts[k][0] - ov.BASE, parts[k][1]) for k in (".text", ".rodata")])

    def test_fixed_placements_require_both_text_and_literals(self):
        obj = ov.Object(words(0x0c000000, 0), {}, [(0, J26, "callee")],
                        {".rodata": (words(42), [])}, 0)
        entry = ov.Placement("unit.c", obj, 64, {"callee": 0x100000, ".rodata": ov.BASE + 80})
        item = {"moves": {"64": 72, "80": 84}, "units": [[0, 1]]}
        body = bytes(72) + words(0x0c048d00, 0, 0, 42)
        args = ([entry, entry], item, {0x100000: 0x123400})
        self.assertEqual(ov.build_effect(*args, body), ([(72, 80)], 2))
        for pos in (72, 84):
            changed = bytearray(body)
            changed[pos] ^= 1
            with self.assertRaisesRegex(ValueError, "Mismatch"):
                ov.build_effect(*args, changed)

    def test_variant_flags_are_release_specific(self):
        for release in ("sep28", "oct26", "usa", "jp"):
            self.assertEqual(version(release, 515, "09559_delta_attack__scene"), "delta")
            self.assertEqual(version(release, 164, "09208_thors_hammer__scene_task"), "early")
        self.assertEqual(version("jp", 611, "09655_delta_attack_short__scene"), "jpdelta")
        self.assertEqual(version("usa", 611, "09655_delta_attack_short__scene"), "delta")
        self.assertEqual(version("jp", 154, "09198_oblivion__opus_runtime"), "quiet")
        self.assertEqual(version("jp", 148, "09192_valefor_summon__opus_runtime"), "jpstdio")
        self.assertEqual(version("oct26", 700, "09744_extract_power__scene"), "extract")
        for release in ("pal", "intl", "jp-intl", "eubeta", "eudemo", "opm"):
            self.assertEqual(version(release, 515, "09559_delta_attack__scene"),
                             "formation" if release == "jp-intl" else "")
            self.assertEqual(version(release, 164, "09208_thors_hammer__scene_task"), "")
            self.assertEqual(version(release, 700, "09744_extract_power__scene"), "")

    def test_split_units_relocate_calls_across_function_boundaries(self):
        obj = ov.Object(words(0x03e00008, 0, 0x0c000000, 0), {"init": 0, "work": 8},
                        [(8, J26, ".text")], {}, 0, {"init": 8, "work": 8})
        entry = ov.Placement("work.c", obj, 64, {})
        item = {"moves": {"64": 80, "72": 96}, "units": [], "functions": {"0": ["work"]}}
        body = bytes(96) + words(0x0c000000 | ((ov.BASE + 80) >> 2), 0)
        self.assertEqual(ov.build_effect([entry], item, {}, body), ([(96, 104)], 1))
        item["moves"]["64"] = 88
        with self.assertRaisesRegex(ValueError, "Mismatch"):
            ov.build_effect([entry], item, {}, body)
        for selection in ({"1": ["init"]}, {"0": ["init", "init"]}, {"0": ["unknown"]}):
            with self.assertRaises(ValueError):
                list(ov.selected_entries([entry], {**item, "functions": selection}))

    def test_imports_require_unique_link_and_consistent_resident_symbols(self):
        code = words(0x0c000000, 0, 1, 2, 3, 4, 0x03e00008, 0)
        obj = ov.Object(code, {}, [(0, J26, "call")], {}, 0)
        entry = ov.Placement("shared.c", obj, 64, {"call": 0x100000})
        linked = ov.relocate(code, obj.relocations, {"call": 0x110000})
        data = bytes(72) + linked + linked
        item = {"moves": {}, "units": []}
        ov.extend_selection([entry], item, data, {72: 104, 104: 136}, {})
        self.assertEqual(item["units"], [])
        ov.extend_selection([entry], item, data, {72: 104}, {0x100000: 0x120000})
        self.assertEqual(item["units"], [])
        resident = {}
        ov.extend_selection([entry], item, data, {72: 104}, resident)
        self.assertEqual(resident, {0x100000: 0x110000})
        self.assertEqual(ov.build_effect([entry], item, resident, data), ([(72, 104)], 1))

    def test_japanese_scene_registry_reuses_pal_units_only_in_jp(self):
        starts = set()
        for i in range(len(ov.OVERLAY_UNITS), len(ov.RELEASE_UNITS)):
            unit = ov.RELEASE_UNITS[i]
            self.assertTrue(Path(unit["src"]).is_file())
            self.assertEqual(list(ov.release_layouts("pal", unit)), [])
            for item in ov.release_layouts("jp", unit):
                self.assertEqual(item["cid"] - ov.FIRST_PAL, 60)
                self.assertNotIn(item["text_start"], starts)
                self.assertEqual(item["text_start"] % 8, 0)
                starts.add(item["text_start"])
            self.assertEqual(ov.RELEASE_UNITS[ov.source_index("jp", i)]["src"], unit["src"])
        self.assertIn(ov.BASE + 0x1880, starts)
        self.assertIn(ov.BASE + 0x64b0, starts)

    def test_paired_callbacks_need_a_verified_neighbor(self):
        stub = words(0x03e00008, 0)
        single = ov.Placement("single.c", ov.Object(stub, {}, [], {}, 0), 64, {})
        pair = ov.Placement("pair.c", ov.Object(stub * 2, {}, [], {}, 0), 112, {})
        data = bytes(64) + stub * 2
        item = {"units": [], "moves": {}}
        gaps = {72: 80}
        ov.callback_pairs([single, pair], item, data, gaps)
        self.assertEqual(item["units"], [])
        item["units"] = [[0, 0]]
        ov.callback_pairs([single, pair], item, data, gaps)
        self.assertEqual(gaps, {})
        self.assertEqual(ov.build_effect([single, pair], item, {}, data), ([(64, 80)], 2))

    def test_runs_cannot_double_count(self):
        selected = [0, 1, 5, 6, 8]
        self.assertEqual(list(ov.indices(ov.compact(selected), 9)), selected)
        for runs in ([[0, 1], [1, 2]], [[-1, 0]], [[0, 9]]):
            with self.assertRaises(ValueError):
                list(ov.indices(runs, 9))
        self.assertEqual(ov.union([(8, 16), (4, 12), (16, 20)]), [(4, 20)])
