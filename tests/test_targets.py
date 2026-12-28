"""Registry and byte-comparison checks that do not require commercial data."""
import hashlib
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from tools import targets
from tools.port_callbacks import CATALOG, table_entries
from tools.verify_target import compare, sections, unit_source, verify


class TargetsTest(unittest.TestCase):
    def test_failed_check_invalidates_assembly_but_failed_proposal_preserves_it(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "fixture"
            folder.mkdir()
            files = [folder / f for f in ("progress.json", "units.elf", "hasm.json", "ee.text.bin",
                                           "image.json", "ee.elf")]
            for output in files:
                output.write_bytes(b"old")
            with (patch("tools.verify_target.Path", return_value=Path(tmp)),
                  patch("tools.verify_target.sections", side_effect=ValueError("broken"))):
                with self.assertRaisesRegex(ValueError, "broken"):
                    verify("fixture", b"", {}, compiled={})
                self.assertTrue(all(f.read_bytes() == b"old" for f in files))
                with self.assertRaisesRegex(ValueError, "broken"):
                    verify("fixture", b"", {})
                self.assertFalse(any(f.exists() for f in files))

    def test_sound_all_validates_each_copy_before_reuse(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            spec = dict(title="fixture", elf_sha256=hashlib.sha256(b"E").hexdigest(),
                        sound_sha256=hashlib.sha256(b"S").hexdigest())
            registry = dict(a=spec, b=spec, c=dict(alias="a"), d={}, missing=spec)

            def inputs(key, _):
                return root / (key + ".elf"), root / (key + ".irx")

            for key in ("a", "b"):
                elf, irx = inputs(key, spec)
                elf.write_bytes(b"E")
                irx.write_bytes(b"S")
            with (patch.object(targets, "REGISTRY", registry), patch.object(targets, "inputs", inputs),
                  patch.object(targets.subprocess, "run") as run, patch("builtins.print")):
                targets.verify_sound_all()
                run.assert_called_once()
                irx.write_bytes(b"bad")
                with self.assertRaisesRegex(ValueError, "sound SHA-256"):
                    targets.verify_sound_all()
                irx.unlink()
                with self.assertRaisesRegex(ValueError, "extract-target"):
                    targets.verify_sound_all()

    def test_release_identity(self):
        self.assertEqual(targets.resolve("sep26"), targets.resolve("eubeta"))
        beta, demo = (targets.resolve(key)[1] for key in ("eubeta", "eudemo"))
        self.assertEqual(beta["elf_sha256"], demo["elf_sha256"])
        self.assertNotEqual(beta["iso_sha256"], demo["iso_sha256"])
        us = [targets.resolve(key)[1] for key in ("usa", "oct26", "sep28")]
        self.assertEqual(len({s["elf"] for s in us}), 1)
        self.assertEqual(len({s["elf_sha256"] for s in us}), 3)
        with self.assertRaises(KeyError):
            targets.resolve("unknown")

    def test_registered_layouts(self):
        occupied = set()
        catalog = json.loads((targets.ROOT / CATALOG).read_bytes())
        for name in targets.REGISTRY:
            key, spec = targets.resolve(name)
            if name != key:
                self.assertNotIn("alias", spec)
                continue
            paths = targets.inputs(key, spec)
            self.assertTrue(occupied.isdisjoint(paths))
            occupied.update(paths)
            if "elf_sha256" not in spec:
                self.assertNotIn("sound_sha256", spec)
                continue
            for field in ("elf_sha256", "sound_sha256"):
                self.assertRegex(spec[field], r"^[0-9a-f]{64}$")
            layout = spec.get("layout", key)
            config = json.loads((targets.ROOT / f"config/targets/{layout}.json").read_text())
            self.assertTrue(config["units"])
            for symbol, address in config["symbols"].items():
                self.assertRegex(symbol, r"^[A-Za-z_]\w*$")
                self.assertTrue(0 <= int(address, 0) <= 0xffffffff, symbol)
            ranges = []
            data_starts = set()
            pools = {}
            entries = list(config["units"].items())
            for function, item in config.get("functions", {}).items():
                self.assertRegex(function, r"^[A-Za-z_]\w*$")
                self.assertNotIn(function, config["symbols"])
                self.assertNotIn(item["unit"], config["units"])
                entries.append((item["unit"], item))
            for unit, item in entries:
                self.assertTrue((targets.ROOT / unit_source(unit)).is_file(), unit)
                address, size = int(item["start"], 0), int(item["size"], 0)
                self.assertGreater(size, 0)
                self.assertEqual((address | size) % 4, 0)
                ranges.append((address, address + size))
                data = []
                for field in ("lit4", "rodata", "data"):
                    if field not in item:
                        continue
                    if (unit, field) in pools:
                        self.assertEqual(pools[unit, field], item[field])
                    else:
                        pools[unit, field] = item[field]
                        data.append(item[field])
                for location in data + item.get("jump_tables", []):
                    start = int(location, 0)
                    self.assertEqual(start % 4, 0)
                    self.assertNotIn(start, data_starts, unit)
                    data_starts.add(start)
            messages = config.get("rodata_strings", {})
            for name, message in messages.items():
                start = int(config["symbols"][name], 0)
                self.assertNotIn(start, data_starts)
                ranges.append((start, start + len(message.encode("cp932")) + 1))
            for name, labels in config.get("string_tables", {}).items():
                start = int(config["symbols"][name], 0)
                self.assertEqual(start % 4, 0)
                self.assertTrue(labels and set(labels) <= messages.keys())
                ranges.append((start, start + 4 * len(labels)))
            for start, names in table_entries(config.get("callback_tables", {}), catalog):
                self.assertTrue(config["symbols"].keys().isdisjoint(names))
                ranges.append((start, start + 4 * len(names)))
            ranges.sort()
            for (_, end), (start, _) in zip(ranges, ranges[1:]):
                self.assertLessEqual(end, start)

    def test_validate_both_files_before_writing(self):
        spec = dict(title="fixture", elf="GAME", elf_sha256=hashlib.sha256(b"A").hexdigest(),
                    sound_sha256=hashlib.sha256(b"B").hexdigest())
        rows = [dict(path="/GAME", lba=0, size=1), dict(path="/IOPSOUND.IRX", lba=1, size=1)]
        with tempfile.TemporaryDirectory() as tmp:
            image = Path(tmp) / "disc.iso"
            paths = Path(tmp) / "GAME", Path(tmp) / "IOPSOUND.IRX"
            with patch("tools.inventory_iop_vu.parse_iso9660_files", return_value=("", rows)), \
                    patch.object(targets, "inputs", return_value=paths), patch("builtins.print"):
                image.write_bytes(b"A".ljust(2048, b"\0") + b"C")
                with self.assertRaisesRegex(ValueError, "sound SHA-256"):
                    targets.extract("fixture", spec, image)
                self.assertFalse(any(path.exists() for path in paths))
                image.write_bytes(b"A".ljust(2048, b"\0") + b"B")
                paths[1].write_bytes(b"keep")
                with self.assertRaisesRegex(ValueError, "overwrite"):
                    targets.extract("fixture", spec, image)
                self.assertEqual(paths[1].read_bytes(), b"keep")
                self.assertFalse(paths[0].exists())

    def test_compare_requires_exact_bounded_bytes(self):
        ref = (0x1000, b"abcd")
        compare("unit", ref, 0x1001, b"bc", 2)
        with self.assertRaisesRegex(ValueError, "mismatch at 0x1002"):
            compare("unit", ref, 0x1001, b"bx", 2)
        for start, data, size in [(0xfff, b"ab", 2), (0x1003, b"dd", 2),
                                  (0x1000, b"", 0), (0x1000, b"a", 2)]:
            with self.assertRaisesRegex(ValueError, "invalid range"):
                compare("unit", ref, start, data, size)
        with self.assertRaises(ValueError):
            sections(b"\x7fELF\x01\x01")
