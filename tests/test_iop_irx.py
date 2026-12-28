"""Full IOP module layout checks without disc images or a MIPS toolchain."""
import hashlib
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import Mock, patch

from iop import driver_data as data, driver_messages, irx, port_sound
from iop.verify_iopsound import IrxImage
from tools.port_units import Object, HI16, LO16, J26, R32


class SoundModule(unittest.TestCase):
    def test_driver_tables(self):
        self.assertEqual(set(irx.STORAGE), set(driver_messages.BUILD_TIMES))
        self.assertEqual(sorted(data.RANDOM_ORDER), list(range(256)))
        self.assertEqual([data.pan_gain(i) for i in (0, 64, 127, 128, 191, 255)], [0, 256, 182, 182, 0, 0])
        self.assertEqual(len(data.rpc_handlers(0x136)), 105)
        self.assertEqual(len(data.rpc_handlers(0x20B)), 108)
        self.assertEqual(data.sequence_handlers(0x20D)[73], "func_0031B0")
        self.assertEqual(data.sequence_handlers(0x212)[73], "func_00460C")

    def test_sections_and_relocations(self):
        # Exercise the actual packer with synthetic C definitions. Keep a
        # deliberately unsorted relocation pair to catch accidental sorting.
        for version, ro_size, data_size, ptr_count in (
                (0x136, 3152, 9728, 291), (0x20B, 3120, 9744, 294),
                (0x20D, 3248, 9744, 294), (0x212, 3312, 9808, 302),
                (0x213, 2928, 9792, 300), (0x214, 3120, 9792, 300)):
            with self.subTest(version=hex(version)), tempfile.TemporaryDirectory() as tmp:
                labels = set(data.sequence_handlers(version)) | set(data.rpc_handlers(version))
                labels.update(entry for entry, _, _ in data.threads(version))
                labels.add("func_015C94")
                funcs = {name: 4 * i for i, name in enumerate(sorted(labels))}
                symbols = {sema: 0x21000 for _, sema, _ in data.threads(version) if sema}
                symbols.update(D_05CB70=0x50000, D_06CB70=0x60000)
                relocs = [(0, HI16, "x"), (8, LO16, "x"), (4, J26, "y")]
                obj = Object(bytes(2048), funcs, relocs, {}, 0)
                text = bytes(16) + obj.text
                with patch.object(irx, "read_object", return_value=obj):
                    packed = irx.build(version, text, [(16, Mock())], symbols)
                path = Path(tmp) / "IOPSOUND.IRX"
                path.write_bytes(packed)
                image = IrxImage(path)
                self.assertEqual(image.e_entry, 16 + funcs["func_015C94"])
                self.assertEqual(image.iopmod["entry"], image.e_entry)
                self.assertEqual(image.iopmod["name"], "IopSoundDriver")
                self.assertEqual(image.iopmod["version"], version)
                self.assertEqual(image.iopmod["data_size"], ro_size + data_size)
                self.assertEqual(image.iopmod["gp"], image.sections[".sbss"]["addr"] + 0x7FF0)
                self.assertEqual(image.text, text)
                self.assertEqual(len(image.rodata), ro_size)
                self.assertEqual(len(image.data), data_size)
                self.assertEqual(image.rel_text, [(16, HI16), (24, LO16), (20, J26)])
                self.assertEqual(len(image.rel_data), ptr_count)
                self.assertEqual(len(set(image.rel_data)), ptr_count)
                self.assertTrue(all(kind == R32 for _, kind in image.rel_data))
                info = image.iopmod["modinfo"]
                self.assertIn((info, R32), image.rel_data)
                name, rev = struct.unpack_from("<II", image.data, info - image.data_vma)
                self.assertEqual(image.read_rodata_cstr(name), "IopSoundDriver")
                self.assertEqual(rev, version)
                self.assertEqual(struct.unpack_from("<I", image.data, 0x810)[0], 16 + funcs["func_002FEC"])

    def test_checks_every_file_byte(self):
        for changed in (b"\1", b"\1\2\4", b"\1\2\3\0"):
            with self.assertRaisesRegex(ValueError, "file mismatch"):
                irx.verify(b"\1\2\3", changed)

    def test_partial_layout_cannot_pass_normal_verification(self):
        image = Mock(raw=b"partial", code_end=128, iopmod={"version": 0x136})
        spec = {"sound_sha256": hashlib.sha256(image.raw).hexdigest()}
        with patch("tools.targets.REGISTRY", {"jp": spec}), \
                patch.object(port_sound, "compile_objects", return_value={}), \
                patch.object(port_sound, "verify_layout", return_value=124):
            with self.assertRaisesRegex(ValueError, "Incomplete IOPSOUND"):
                port_sound.run(image, [])


if __name__ == "__main__":
    unittest.main()
