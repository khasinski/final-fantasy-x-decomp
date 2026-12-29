"""ELF packaging and data relocation checks without commercial inputs."""
import json
from pathlib import Path
import struct
import tempfile
import unittest

from tools import ee_demo_data, ee_demo_ppp, ee_elf, ee_us_data, target_image as image
from tools.targets import REGISTRY
from tools.verify_target import sections


class EeImageTest(unittest.TestCase):
    def test_demo_grid_tags(self):
        tags = list(ee_demo_data.tag_shapes())
        self.assertEqual(len(tags), 16)
        for i, shape in enumerate(tags):
            self.assertEqual(len(shape), 0x70)
            self.assertEqual(struct.unpack_from("<I", shape, 108)[0], 0x50000006)
            tex0, = struct.unpack_from("<Q", shape, 48)
            self.assertEqual((tex0 >> 37) & 0x3fff, 0x38f0 + (i & 4))
            x0, y0, x1, top, left, y1, right, bottom = struct.unpack_from("<8h", shape, 64)
            self.assertEqual((x0, x1, y0, y1), (left, right, top, bottom))
            self.assertEqual(y1 - y0, 224 if i < 8 else 290)

    def test_demo_grid_particles_require_six_pal_parts(self):
        source = {".data": (ee_demo_ppp.PAL_HEAP, bytes(64))}
        with self.assertRaisesRegex(ValueError, "six-part"):
            list(ee_demo_ppp.initializers(lambda _: 0, source))

    def test_demo_handlers_and_starting_nodes(self):
        symbols = json.loads(Path("config/targets/eudemo.json").read_text())["symbols"]

        def resolve(label):
            return image.address(label, symbols)

        functions = {"Native_01eb_VibrateSetStreamCommon": "0x101010"}
        with self.assertRaisesRegex(ValueError, "Unlinked script handler"):
            list(ee_demo_data.initializers(resolve, functions))
        functions["Native_9000_DebugPrint"] = "0x121212"
        items = list(ee_demo_data.initializers(resolve, functions))
        self.assertIn((".data", resolve("g_AtelNativeTableId9") + 12,
                       struct.pack("<I", 0x121212), "func_pointers"), items)
        [(start, data)] = [(a, b) for _, a, b, owner in items if owner == "grid_nodes"]
        self.assertEqual(start + len(data), resolve("g_AbmapStartNodeListsType2"))
        self.assertEqual(struct.unpack_from("<4H", data, len(data)-8), (449, 450, 0xffff, 0))

    def test_demo_viewer_root_points_to_the_project_name(self):
        functions = {"Native_01eb_VibrateSetStreamCommon": "0x101010",
                     "Native_9000_DebugPrint": "0x121212"}
        for key in ("eudemo", "opm", "sep28"):
            with self.subTest(key=key):
                symbols = json.loads(Path("config/targets", key + ".json").read_text())["symbols"]
                recipe = json.loads((image.DATA / (key + ".json")).read_text())

                def resolve(label):
                    return image.address(label, symbols)

                items = list(ee_demo_data.initializers(resolve, functions, recipe["demo_initializers"]))
                [root] = [raw for name, pos, raw, _ in items
                          if name == ".data" and pos == resolve("g_ChrViewerRoot")]
                addr, = struct.unpack("<I", root)
                self.assertTrue(any(name == ".rodata" and pos <= addr < pos + len(raw)
                                    and raw[addr-pos:addr-pos+5] == b"prot\0"
                                    for name, pos, raw, _ in items))

    def test_invalid_demo_initializer_set_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "Unknown demo"):
            list(ee_demo_data.initializers(lambda _: 0, {}, "unknown"))

    def test_magazine_angle_pool(self):
        from tools import ee_opm_lit4
        [(section, pos, raw, _)] = list(ee_opm_lit4.initializers())
        self.assertEqual(section, ".lit4")
        base, length = ee_elf.LAYOUTS["opm"].sections()[section]
        self.assertEqual((pos - base, base + length - pos - len(raw)), (1188, 16))
        values = struct.unpack("<108f", raw)
        self.assertEqual(values.count(values[1]), 17)
        self.assertAlmostEqual(values[1], 62.83184, places=5)
        self.assertEqual(values.count(-values[1]), 17)
        self.assertEqual(values.count(values[0] / 2), 2)

    def test_absent_pal_pointer_storage_is_explicit(self):
        sites = [(0x100, "func"), (0x104, "data"), (0x108, "func")]
        mapping = [(0x100, 0x104, 0x300)]

        def relocate(start, count):
            recipe = {"omitted_pointers": [[hex(start), count]]}
            return list(image.relocated_sites(sites, recipe, mapping))

        self.assertEqual(relocate(0x104, 2), [(0x300, "func")])
        with self.assertRaisesRegex(ValueError, "Overlapping"):
            relocate(0x100, 3)
        with self.assertRaisesRegex(ValueError, "Unknown omitted"):
            relocate(0x104, 3)
        with self.assertRaisesRegex(ValueError, "Missing or ambiguous"):
            relocate(0x104, 1)

    def test_us_name_conversion_round_trip(self):
        wide, inverse = ee_us_data.name_tables()
        self.assertEqual(len(inverse), 512)
        codes = struct.unpack("<256H", inverse)
        self.assertEqual((codes[0], codes[0x3c], codes[0x50], codes[0x89]), (0, 0x44, 0x2c30, 0x2c63))
        offset = 0
        while True:
            base, count = struct.unpack_from("<HH", wide, offset)
            offset += 4
            if not count:
                self.assertEqual((base, offset), (0, len(wide)))
                break
            for i, index in enumerate(struct.unpack_from(f"<{count}H", wide, offset)):
                self.assertEqual(codes[index], base + i)
            offset += 2 * count

    def test_us_initializers_use_linked_addresses(self):
        name = "Native_01eb_VibrateSetStreamCommon"
        with self.assertRaisesRegex(ValueError, "Unlinked vibration"):
            list(ee_us_data.initializers(lambda _: 0, {}))
        for key in ("usa", "oct26"):
            symbols = json.loads(Path("config/targets", key + ".json").read_text())["symbols"]
            recipe = json.loads((image.DATA / (key + ".json")).read_text())

            def resolve(label):
                return image.address(label, symbols)

            items = list(ee_us_data.initializers(resolve, {name: "0x123456"}))
            self.assertIn((".data", resolve("g_AtelNativeTableId0") + 0x1ebc,
                           struct.pack("<I", 0x123456), "func_pointers"), items)
            if key == "oct26":
                items.extend(ee_us_data.preview_initializers(resolve))
            self.assertEqual(recipe["us_initializers"], "preview" if key == "oct26" else "retail")
            for section, pos, blob, _ in items:
                start, size = ee_elf.LAYOUTS[key].sections()[section]
                self.assertTrue(start <= pos < pos + len(blob) <= start + size)

    def test_unused_native_requires_a_matching_unlinked_slot(self):
        spans = {".data": (0x3000, 4), ".rodata": (0x4000, 4), ".lit4": (0x5000, 4)}
        source = {".data": (0x100, struct.pack("<I", 0x135b10))}
        source.update({".rodata": (0x200, bytes(4)), ".lit4": (0x300, bytes(4))})
        name = "Native_0259_SetMessageSpeed"
        recipe = dict(regions={".data": [["0x3000", "0x100"]], ".rodata": [["0x4000", None]],
                               ".lit4": [["0x5000", None]]},
                      settings={}, timestamps={}, bss=[], unused_natives=[name])
        pointers = [(0x100, "func")]
        out, stats = image.assemble_data(spans, source, recipe, {}, {}, [], pointers)
        self.assertEqual(out[".data"], bytes(4))
        self.assertEqual(stats["unused_natives"], 4)
        with self.assertRaisesRegex(ValueError, "Invalid unused native"):
            image.assemble_data(spans, source, recipe, {}, {name: "0x135b10"}, [], pointers)
        with self.assertRaisesRegex(ValueError, "Missing native slots"):
            image.assemble_data(spans, source, recipe, {}, {}, [], [])

    def test_registered_layouts(self):
        for key, spec in REGISTRY.items():
            if "elf_sha256" not in spec:
                continue
            with self.subTest(key=key):
                layout_key = spec.get("layout", key)
                layout = ee_elf.LAYOUTS[layout_key]
                spans = layout.sections()
                payload = {name: bytes([i + 1]) * size for i, (name, (_, size)) in enumerate(spans.items())}
                blob = ee_elf.pack(layout, payload)
                ee_elf.check_layout(layout, blob)
                result = sections(blob)
                for name, (start, _) in spans.items():
                    self.assertEqual(result[name], (start, payload[name]))
                self.assertEqual(struct.unpack_from("<H", blob, 44)[0], 3 if layout.split_load else 2)
                self.assertEqual(struct.unpack_from("<I", result[".reginfo"][1], 20)[0],
                                 spans[".lit4"][0] + 0x7ff0)
                if layout.sdata:
                    addr, data = result[".sdata"]
                    self.assertEqual(data, b"1.1\0" + struct.pack("<I", addr) + b"%d\0")
                else:
                    self.assertNotIn(".sdata", result)
                path = image.DATA / (layout_key + ".json")
                self.assertEqual(path.is_file(), bool(spec.get("full_image")))
                if spec.get("full_image"):
                    self.assertTrue(spec["full_text"])
                    recipe = json.loads(path.read_text())
                    symbols = json.loads(Path("config/targets", layout_key + ".json").read_text())["symbols"]
                    source = {n: (a, bytes(s)) for n, (a, s) in ee_elf.LAYOUTS["pal"].sections().items()}
                    regions = list(image.regions(spans, source, recipe, symbols))
                    mapping = [(old, old + end - start, start) for _, start, end, old in regions if old is not None]
                    sites = image.pointer_sites(image.DATA / "pal_pointers.tsv")
                    for site, _ in image.relocated_sites(sites, recipe, mapping):
                        self.assertEqual(site % 4, 0)
                    for name in recipe["timestamps"] | recipe["settings"]:
                        self.assertIn(name, symbols)

    def test_layout_check_ignores_only_payload(self):
        layout = ee_elf.LAYOUTS["jp-intl"]
        parts = {n: bytes(size) for n, (_, size) in layout.sections().items()}
        blob = bytearray(ee_elf.pack(layout, parts))
        blob[ee_elf.PAGE] = 1
        ee_elf.check_layout(layout, blob)
        for pos in (0x18, ee_elf.PAGE + layout.text, len(blob)-1):
            blob[pos] ^= 1
            with self.assertRaises(ValueError):
                ee_elf.check_layout(layout, blob)
            blob[pos] ^= 1
        with self.assertRaisesRegex(ValueError, "layout"):
            ee_elf.pack(layout, parts | {".text": b""})

    def test_relocations_and_linked_data_take_precedence(self):
        spans = {".data": (0x3000, 16), ".rodata": (0x4000, 8), ".lit4": (0x5000, 4)}
        source = {".data": (0x100, struct.pack("<4I", 0x100008, 0x204, 0xabcdef, 0x300)),
                  ".rodata": (0x200, b"old!name"), ".lit4": (0x400, b"swap")}
        recipe = dict(regions={".data": [["start", "0x100"]], ".rodata": [["0x4000", "0x200"]],
                               ".lit4": [["0x5000", None]]},
                      settings={}, timestamps={}, bss=[["0x300", "0x310", "0x6000"]])
        functions = {"func_00100008": "0x123456"}
        linked = [(".rodata", 0x4000, b"jump")]
        pointers = [(0x100, "func"), (0x104, "data"), (0x10c, "data")]
        args = (spans, source, recipe, {"start": "0x3000"})
        out, stats = image.assemble_data(*args, functions, linked, pointers)
        self.assertEqual(out[".data"], struct.pack("<4I", 0x123456, 0x4004, 0xabcdef, 0x6000))
        self.assertEqual(out[".rodata"], b"jumpname")
        self.assertEqual(out[".lit4"], bytes(4))
        self.assertEqual(sum(stats.values()), 28)
        with self.assertRaisesRegex(ValueError, "Unlinked"):
            image.assemble_data(*args, {}, linked, pointers)
        with self.assertRaisesRegex(ValueError, "Unlinked draw handler"):
            image.assemble_data(spans, source, recipe | {"draw_handlers": {"0": "0x123456"}},
                                args[-1], functions, linked, pointers)
        with self.assertRaisesRegex(ValueError, "product length"):
            image.assemble_data(spans, source, recipe | {"save_product": "X"*16},
                                args[-1], functions, linked, pointers)
        with self.assertRaisesRegex(ValueError, "overlapping"):
            image.assemble_data(*args, functions, [(".data", 0x3000, b"data")], pointers)
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            image.translate(0x108, [(0x100, 0x110, 0x300), (0x108, 0x110, 0x500)])

    def test_reject_duplicate_pointer_and_bad_link_output(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "pointers"
            path.write_text("0x100 data 2 8\n0x108 func 1 4\n")
            with self.assertRaisesRegex(ValueError, "Overlapping"):
                list(image.pointer_sites(path))
        item = dict(unit="demo", section=".rodata.cjt0", start="0x1000", bytes=4)
        progress = dict(ranges=[item])
        linked = {".part0": (0x1000, b"jump")}
        self.assertEqual(list(image.linked_data(progress, linked)), [(".rodata", 0x1000, b"jump")])
        with self.assertRaisesRegex(ValueError, "missing or shifted"):
            list(image.linked_data(progress, {".part0": (0x1004, b"jump")}))
