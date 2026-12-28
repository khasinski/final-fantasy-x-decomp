"""Partial EE builds must work with just the shared sources, before any PAL split."""
from pathlib import Path
import struct
import sys
import tempfile
import unittest

from tools.port_units import read_object, source_units
from tools.verify_target import CC, assemble_strings, assembly_sizes, build, compile_units, sections, text_objects, unit_flags


class SourceTest(unittest.TestCase):
    def test_string_requires_a_mapped_name_and_no_embedded_terminator(self):
        for name, message in [("missing", "a"), ("msg", "a\0b"), ("bad:", "a")]:
            with self.subTest(name=name), self.assertRaises(ValueError):
                assemble_strings({name: message}, {"msg": "0x1000", "bad:": "0x1008"}, Path("."))

    def test_string_table_rejects_an_unlinked_entry(self):
        with self.assertRaisesRegex(ValueError, "pointer table"):
            assemble_strings({}, {"table": "0x1000"}, Path("."), {"table": ["missing"]})

    def test_early_menu_delay_slot_option(self):
        unit = "game/menu/to/to_21FDD8"
        for key in ("jp", "sep28", "opm", "eudemo", "eubeta"):
            self.assertEqual(unit_flags(key, unit)[-2:], ["-Btools/cc/ee-as-delay/", "-Wa,-mips4"])
        for key in ("oct26", "usa", "jp-intl", "intl", "pal"):
            self.assertEqual(unit_flags(key, unit), ["-O2", "-G0"])

    def test_japanese_save_menu_assembler_option_is_local(self):
        unit = "game/menu/tk/tk_23CBD0"
        flag = "-Wa,-al=/dev/null"
        self.assertIn(flag, unit_flags("jp", unit))
        for key in ("jp-intl", "pal", "usa", "eudemo"):
            self.assertNotIn(flag, unit_flags(key, unit))
        self.assertNotIn(flag, unit_flags("jp", "game/menu/tk/tk_23C658"))
        self.assertIn("-Wa,-mips4", unit_flags("jp", "game/movie/movie_str"))

    def test_available_sources(self):
        rejected = {}
        units = set(source_units(rejected))
        self.assertIn("game/sa/sa_task", units)
        self.assertIn("sdk/newlib/libc/machine/r5900/memchr", units)
        self.assertIn("sdk/libkernl/tty", units)
        korean = {"game/op/op_deferred", "game/op/op_filter_color",
                  "game/op/op_filter_light", "game/op/op_filter_overlay"}
        self.assertTrue(units.isdisjoint(korean))
        self.assertEqual(set(source_units(rejected, "intl")), units | korean)
        for key in ("pal", "jp-intl", "jp", "usa", "oct26", "sep28", "opm", "eudemo", "eubeta"):
            extra = {"game/tk/demo_disc"} if key in ("sep28", "opm", "eudemo", "eubeta") else set()
            self.assertEqual(set(source_units(rejected, key)), units | extra, key)
        self.assertFalse(rejected)


@unittest.skipUnless(sys.platform == "linux" and Path(CC).exists(), "requires the Linux EE compiler")
class SourceBuildTest(unittest.TestCase):
    def test_diagnostic_strings_have_separate_addresses_and_cp932_terminators(self):
        messages = {"msg": "TK:%d\n", "label": "日本"}
        addresses = {"msg": "0x1000", "label": "0x1010"}
        with tempfile.TemporaryDirectory() as tmp:
            obj, placements = assemble_strings(messages, addresses, Path(tmp))
            parts = sections(obj.read_bytes())
            self.assertEqual(len(placements), 2)
            for addr, size, _, region, name, section, _ in placements:
                self.assertEqual(region, ".rodata")
                self.assertEqual(addr, int(addresses[name], 0))
                raw = messages[name].encode("cp932") + b"\0"
                self.assertEqual(size, len(raw))
                self.assertEqual(parts[section][1], raw)

    def test_korean_filter_is_counted_as_assembly(self):
        unit = "game/op/op_filter_color"
        with tempfile.TemporaryDirectory() as tmp:
            data = compile_units("intl", {}, Path(tmp), [unit])[unit].read_bytes()
            obj = read_object(data)
            addresses = {name: hex(pos) for name, pos in obj.definitions.items()}
            self.assertEqual(assembly_sizes(data, addresses), {"op_filter_color": 528})
            self.assertEqual(len(obj.extras[".data"][0]), 128)

    def test_movie_command_debug_variants(self):
        unit = "game/movie/movie_str"
        with tempfile.TemporaryDirectory() as tmp:
            for key, size in (("pal", 1092), ("eudemo", 1100), ("usa", 1292)):
                with self.subTest(key=key):
                    data = compile_units(key, {}, Path(tmp), [unit])[unit].read_bytes()
                    obj = read_object(data, partial=True)
                    start = obj.definitions["MovieDecoder_runCommand"]
                    self.assertEqual(obj.sizes["MovieDecoder_runCommand"], size)
                    names = {symbol for offset, _, symbol in obj.relocations if start <= offset < start + size}
                    self.assertEqual("TODebugGetPadPrintFlag" in names, key != "pal")
                    self.assertEqual("TODapsPrintf" in names, key == "usa")
                    self.assertEqual(".rodata" in names, key == "usa")

    def test_font_is_embedded_data_before_the_path_helpers(self):
        unit = "game/yi/yi_17A600"
        with tempfile.TemporaryDirectory() as tmp:
            blob = compile_units("jp-intl", {}, Path(tmp), [unit])[unit].read_bytes()
            obj = read_object(blob)
            self.assertEqual(obj.definitions["yiSplitPath"], 512)
            names = {name: hex(pos) for name, pos in obj.definitions.items()}
            self.assertEqual(text_objects(blob, names), {"g_YiAsciiFont8x8": "0x0"})

    def test_startup_and_first_game_functions(self):
        crt, gs, model = "sdk/crt0", "game/main/sg_1000C8", "game/chr/chr_model"
        with tempfile.TemporaryDirectory() as tmp:
            for key, flags, size in (("pal", [], 200), ("jp", ["FFX_CRT_EARLY"], 184)):
                objects = compile_units(key, {"defines": flags}, Path(tmp), [crt, gs, model])
                data = objects[crt].read_bytes()
                startup = read_object(data)
                self.assertEqual(len(startup.text), size)
                self.assertEqual(startup.sizes["func_001000C0"], 8)
                self.assertEqual(assembly_sizes(data, {n: hex(p) for n, p in startup.definitions.items()}),
                                 startup.sizes)
                self.assertEqual("_InitSys" in {r[2] for r in startup.relocations}, key == "pal")
                self.assertEqual(read_object(objects[gs].read_bytes()).sizes, {"func_001000C8": 60})
                character = read_object(objects[model].read_bytes())
                self.assertEqual(len(character.text), 0x7d0)
                self.assertEqual(set(character.sizes), {"SG_InitBoneIdentity", "Ch_ModelGetData",
                                 "Ch_ModelDataMapping", "Ch_ModelPurgePacket", "Ch_ModelCreatePacket"})

    def test_partial_unit_cannot_be_linked_whole(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            unit = "game/sa/sa_task"
            objects = compile_units("usa", {}, root, [unit])
            data = objects[unit].read_bytes()
            with self.assertRaisesRegex(ValueError, "omitted"):
                read_object(data)
            partial = read_object(data, partial=True)
            self.assertIn("sa_task_buff_size_get", partial.sizes)
            self.assertNotIn("SaCallOnStack", partial.sizes)
            with self.assertRaisesRegex(ValueError, "incomplete object"):
                build("usa", {"units": {unit: {}}}, root, {}, objects)

    def test_newlib_and_kernel_stubs(self):
        with tempfile.TemporaryDirectory() as tmp:
            tty = "sdk/libkernl/tty"
            memchr = "sdk/newlib/libc/machine/r5900/memchr"
            objs = compile_units("usa", {}, Path(tmp), [tty, memchr])
            lib = read_object(objs[memchr].read_bytes())
            self.assertEqual(lib.sizes["memchr"], len(lib.text))
            data = objs[tty].read_bytes()
            self.assertNotIn(".ffx_omitted", sections(data))
            kernel = read_object(data)
            sizes = assembly_sizes(data, {n: hex(p) for n, p in kernel.definitions.items()})
            self.assertEqual(len(sizes), 140)
            self.assertEqual(set(sizes.values()), {16})
            self.assertEqual(struct.unpack_from("<4I", kernel.text, kernel.definitions["ResetEE"]),
                             (0x24030001, 0x0000000c, 0x03e00008, 0))
