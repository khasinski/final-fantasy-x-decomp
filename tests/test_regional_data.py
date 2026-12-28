"""Regional C inputs must survive compilation, linking and final packing."""
import json
from pathlib import Path
import unittest

from tools.regional_data import Input, check_input, destination, plan
from tools.status_sections import Provenance
from tools.target_image import assemble_data, linked_data
from tools.targets import REGISTRY, inputs
from tools.verify_target import sections

FOLDER = Path("build/targets/intl")
REFERENCE = inputs("intl", REGISTRY["intl"])[0]


class RegionalData(unittest.TestCase):
    def test_registered_layouts(self):
        for key, spec in REGISTRY.items():
            if key == "pal" or "elf_sha256" not in spec:
                continue
            with self.subTest(target=key):
                layout = spec.get("layout", key)
                recipe = json.loads(Path(f"config/ee_data/{layout}.json").read_bytes())
                symbols = json.loads(Path(f"config/targets/{layout}.json").read_bytes())["symbols"]
                policy = recipe["c_data"]
                self.assertTrue(all(why.strip() for why in policy["exclude"].values()))
                items = plan(layout, recipe, symbols)
                self.assertGreater(len(items), 0)
                self.assertEqual(len(items) + len(policy["exclude"]), 509)
                self.assertEqual(sum(r.size for r in items if r.origin == "generated"), 32768)
                spans = sorted((r.address, r.address + r.size) for r in items)
                for (_, end), (start, _) in zip(spans, spans[1:]):
                    self.assertLessEqual(end, start)

    def test_one_translation_for_every_byte(self):
        first = (0x100, 0x104, 0x3000)
        self.assertEqual(destination(0x102, 4, [first, (0x104, 0x108, 0x3004)]), 0x3002)
        for extra in ([], [(0x105, 0x108, 0x3005)], [(0x104, 0x108, 0x3008)],
                      [(0x103, 0x108, 0x3003)], [(0x101, 0x104, 0x3100)]):
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                destination(0x102, 4, [first, *extra])

    def test_input_size_and_relocations(self):
        item = Input("owner", ".data.mask", 0x3001, 3)
        good = {item.section: (0, b"abc")}
        check_input(item, good)
        for bad in ({}, {item.section: (0, b"abcd")}, {item.section: (0, b"ab")},
                    good | {".rel.data.mask": (0, bytes(8))},
                    good | {".rela.data.mask": (0, bytes(12))}):
            with self.subTest(parts=bad), self.assertRaises(ValueError):
                check_input(item, bad)

    def test_stale_link_cannot_restore_retail_bytes(self):
        expected = [Input("owner", ".data.mask", 0x3001, 3)]
        row = dict(unit="owner", section=".data", input_section=".data.mask",
                   start="0x3001", bytes=3)
        part = {".part0": (0x3001, b"abc")}
        self.assertEqual(list(linked_data(dict(ranges=[row]), part, expected)),
                         [(".data", 0x3001, b"abc", "c_data")])
        for rows, elf in (([], {}), ([row], {}), ([row], {".part0": (0x3000, b"abc")}),
                          ([row], {".part0": (0x3001, b"ab")}),
                          ([row | dict(unit="other")], part),
                          ([row | dict(input_section=".data.other")], part),
                          ([{k: v for k, v in row.items() if k != "input_section"}], part)):
            with self.subTest(rows=rows, elf=elf), self.assertRaises(ValueError):
                list(linked_data(dict(ranges=rows), elf, expected))

    def test_no_copy_or_recipe_write_inside_input(self):
        spans = {".data": (0x3000, 12), ".rodata": (0x4000, 4), ".lit4": (0x5000, 4)}
        source = {".data": (0x100, b"abOLDxyz\x02\x01\0\0"),
                  ".rodata": (0x200, bytes(4)), ".lit4": (0x300, bytes(4))}
        recipe = dict(settings={}, timestamps={}, bss=[], regions={
            ".data": [["0x3000", "0x100"], ["0x3004", "0x104"]],
            ".rodata": [["0x4000", None]], ".lit4": [["0x5000", None]]})
        trace = Provenance(spans)
        inputs = [(".data", 0x3002, b"n\0w", "c_data"),
                  (".data", 0x3005, b"123", "generated")]
        calls = []

        def place(*args):
            calls.append(args)
            trace.place(*args)

        out, _ = assemble_data(spans, source, recipe, {}, {}, inputs, [(0x108, "data")], trace=place)
        self.assertEqual(out[".data"], b"abn\0w123\x02\x30\0\0")
        self.assertEqual([(a, z) for _, a, z, k in calls if k == "pal_copy"],
                         [(0x3000, 2), (0x3008, 4)])
        counts = trace.content(out[".data"])
        self.assertEqual(counts["c_data"], dict(bytes=3, zero_bytes=1, nonzero_bytes=2))
        self.assertEqual(counts["generated"]["nonzero_bytes"], 3)
        self.assertEqual(counts["pal_copy"]["bytes"], 2)
        self.assertEqual(counts["pal_relocated"]["bytes"], 4)
        self.assertEqual(sum(r["bytes"] for r in counts.values()), 12)
        with self.assertRaisesRegex(ValueError, "overlapping"):
            assemble_data(spans, source, recipe | {"settings": {"0x3003": 0}}, {}, {}, inputs, [])
        with self.assertRaisesRegex(ValueError, "overlapping"):
            assemble_data(spans, source, recipe, {}, {}, inputs + [(".data", 0x3002, b"n")], [])
        with self.assertRaisesRegex(ValueError, "overlapping"):
            assemble_data(spans, source, recipe, {}, {}, inputs * 2, [])
        with self.assertRaisesRegex(ValueError, "overlapping"):
            assemble_data(spans, source, recipe, {}, {}, inputs, [(0x104, "data")])


class InternationalData(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.recipe = json.loads(Path("config/ee_data/intl.json").read_bytes())
        cls.layout = json.loads(Path("config/targets/intl.json").read_bytes())
        cls.items = plan("intl", cls.recipe, cls.layout["symbols"])

    def test_owner_coverage(self):
        self.assertEqual(len(self.items), 504)
        self.assertEqual(len({r.address for r in self.items}), len(self.items))
        self.assertEqual(sum(r.size for r in self.items), 1137610)
        self.assertEqual(sum(r.size for r in self.items if r.origin == "generated"), 32768)
        partial = {r["unit"] for r in self.layout["functions"].values()}
        selected = [r for r in self.items if r.unit in partial]
        self.assertEqual((len(selected), sum(r.size for r in selected)), (34, 784))
        self.assertTrue(all(r.unit in self.layout["units"] or r.unit in partial for r in self.items))

    def test_inventory_drift_and_alias_conflict(self):
        policy = self.recipe["c_data"]
        with self.assertRaisesRegex(ValueError, "inventory"):
            plan("intl", self.recipe | {"c_data": policy | {"objects": 503}}, self.layout["symbols"])
        with self.assertRaisesRegex(ValueError, "alias"):
            plan("intl", self.recipe, self.layout["symbols"] | {"D_00300500": "0x0"})

    @unittest.skipUnless((FOLDER / "units.elf").exists() and REFERENCE.exists(),
                         "requires make verify-target TARGET=intl")
    def test_every_linked_input(self):
        progress = json.loads((FOLDER / "progress.json").read_bytes())
        linked = sections((FOLDER / "units.elf").read_bytes())
        base, data = sections(REFERENCE.read_bytes())[".data"]
        mixed = storage = nonzero = 0
        for section, addr, raw, *tag in linked_data(progress, linked, self.items):
            if tag not in (["c_data"], ["generated"]):
                continue
            self.assertEqual(section, ".data")
            self.assertEqual(raw, data[addr-base:addr-base+len(raw)], hex(addr))
            if any(raw):
                mixed += len(raw)
                nonzero += len(raw) - raw.count(0)
            else:
                storage += len(raw)
        self.assertEqual((mixed, storage, nonzero), (46923, 1090687, 40651))
