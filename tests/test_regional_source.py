"""Run python3 -B -m tests.test_regional_source -v after linking all nine releases.

The direct command requires every input. Test discovery also works on checkouts
without the local retail files or linked units and skips those releases.
"""
import hashlib
import json
from pathlib import Path
import unittest
from unittest.mock import Mock, patch

from tools import target_image
from tools.ee_elf import LAYOUTS, file_offset
from tools.targets import REGISTRY, inputs
from tools.verify_target import sections


class RegionalSource(unittest.TestCase):
    def altered_pal(self, progress, policy):
        """Join actual input sections to PAL addresses, including generated arrays."""
        manifest = {}
        for line in Path("config/c_data.tsv").read_text().splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            unit, section, addr, length, *_ = line.split()
            self.assertNotIn((unit, section), manifest)
            manifest[unit, section] = int(addr, 0), int(length, 0)

        ranges = []
        for row in progress["ranges"]:
            if "input_section" not in row:
                continue
            self.assertEqual(row["section"], ".data")
            addr, size = manifest.pop((row["unit"], row["input_section"]))
            self.assertEqual(size, row["bytes"], hex(addr))
            self.assertGreater(size, 0)
            ranges.append((addr, addr + size))
        self.assertTrue(ranges)
        self.assertEqual(len(ranges), policy["objects"])

        pal = REGISTRY["pal"]
        raw = inputs("pal", pal)[0].read_bytes()
        self.assertEqual(hashlib.sha256(raw).hexdigest(), pal["elf_sha256"])
        base, data = sections(raw)[".data"]
        self.assertEqual(raw[file_offset(base):file_offset(base + len(data))], data)
        altered = bytearray(raw)
        invert = bytes(reversed(range(256)))
        cursor, flipped = base, 0
        for start, end in sorted(ranges):
            # Monotone disjoint slices ensure no byte can be flipped twice.
            self.assertGreaterEqual(start, cursor, hex(start))
            self.assertLessEqual(end, base + len(data))
            span = slice(file_offset(start), file_offset(end))
            altered[span] = raw[span].translate(invert)
            flipped += end - start
            cursor = end
        self.assertEqual(flipped, policy["bytes"])
        self.assertNotEqual(altered, raw)
        return bytes(altered)

    def check_release(self, key):
        spec = REGISTRY[key]
        layout = spec.get("layout", key)
        folder = Path("build/targets") / key
        original = inputs(key, spec)[0]
        if __name__ != "__main__" and not all(p.is_file() for p in (
                inputs("pal", REGISTRY["pal"])[0], original, folder / "units.elf",
                folder / "progress.json", folder / "hasm.json", folder / "ee.text.bin")):
            self.skipTest(f"requires retail inputs and linked units for {key}")

        progress = json.loads((folder / "progress.json").read_bytes())
        policy = json.loads((target_image.DATA / f"{layout}.json").read_bytes())["c_data"]
        altered = self.altered_pal(progress, policy)
        # Substitute only the packer's PAL input and its expected hash. The
        # registry on disk, the real PAL file and every regional check stay intact.
        source = Mock(spec=Path)
        source.read_bytes.return_value = altered
        pal = REGISTRY["pal"] | {"elf_sha256": hashlib.sha256(altered).hexdigest()}
        with patch.object(target_image, "inputs", return_value=(source,)) as lookup, \
                patch.object(target_image, "REGISTRY", REGISTRY | {"pal": pal}):
            image, stats = target_image.rebuild(key, folder, LAYOUTS[layout])
        lookup.assert_called_once_with("pal", pal)
        source.read_bytes.assert_called_once_with()
        self.assertEqual(stats["c_data"] + stats["generated"], policy["bytes"])
        self.assertEqual(hashlib.sha256(image).hexdigest(), spec["elf_sha256"])
        self.assertEqual(image, original.read_bytes())

    def test_intl(self):
        self.check_release("intl")

    def test_jp_intl(self):
        self.check_release("jp-intl")

    def test_usa(self):
        self.check_release("usa")

    def test_oct26(self):
        self.check_release("oct26")

    def test_sep28(self):
        self.check_release("sep28")

    def test_eudemo(self):
        self.check_release("eudemo")

    def test_eubeta(self):
        self.check_release("eubeta")

    def test_opm(self):
        self.check_release("opm")

    def test_jp(self):
        self.check_release("jp")


if __name__ == "__main__":
    unittest.main()
