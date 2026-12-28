"""Verify the frozen 8b split survey and bounds observed on the original discs."""
import csv
import json
from collections import Counter
from pathlib import Path
import unittest

from tools.targets import REGISTRY, inputs
from tools.verify_target import sections


def survey():
    with Path("docs/pal_data_8c.tsv").open() as stream:
        yield from csv.DictReader(stream, delimiter="\t")


class SplitSurvey(unittest.TestCase):
    def test_survey(self):
        nonzero = Counter()
        end = 0x300500
        candidates = 0
        for r in survey():
            start, size = int(r["PAL"], 0), int(r["bytes"])
            with self.subTest(address=r["PAL"]):
                self.assertGreaterEqual(start, end)
                end = start + size
                self.assertLessEqual(end, 0x568e9c)
                self.assertTrue(r["evidence"] and r["owner"])
                if r["owner"] != "-":
                    self.assertTrue((Path("src") / r["owner"]).is_file())
                nz = int(r["nonzero_bytes"])
                self.assertTrue(0 < nz <= size)
                nonzero[r["kind"]] += nz
                estimate = int(r["candidate_bytes"])
                self.assertTrue(0 <= estimate <= size)
                candidates += estimate
        self.assertEqual(nonzero, dict(asset=55339, generated=32649, table=6945,
                                       scalar=188, unknown=107))
        self.assertEqual(candidates, 44834)

    @unittest.skipUnless(inputs("pal", REGISTRY["pal"])[0].is_file(), "needs the PAL executable")
    def test_original_content(self):
        base, data = sections(inputs("pal", REGISTRY["pal"])[0].read_bytes())[".data"]
        for r in survey():
            offset = int(r["PAL"], 0) - base
            span = data[offset:offset + int(r["bytes"])]
            self.assertEqual(len(span) - span.count(0), int(r["nonzero_bytes"]), r["PAL"])

    def test_script_pointer_and_pad_table_separation(self):
        # An invariant distance gives no evidence that the first object fills it.
        with Path("docs/pal_c_data.tsv").open() as stream:
            rows = {r["symbol"]: r for r in csv.DictReader(stream, delimiter="\t")}
        first, last = "g_OpuCurrentScriptSub", "g_TkPadButtonBitTable"
        self.assertEqual(int(rows[first]["bytes"]), 4)
        for key, spec in REGISTRY.items():
            if "elf_sha256" not in spec:
                continue
            with self.subTest(target=key):
                if key == "pal":
                    start, stop = (int(rows[n]["PAL"], 0) for n in (first, last))
                else:
                    layout = spec.get("layout", key)
                    names = json.loads(Path(f"config/targets/{layout}.json").read_bytes())["symbols"]
                    start, stop = (int(names[n], 0) for n in (first, last))
                self.assertEqual(stop - start, 0x10010)
                path = inputs(key, spec)[0]
                if path.is_file():
                    base, data = sections(path.read_bytes())[".data"]
                    self.assertEqual(data[start-base:stop-base], bytes(stop-start))

