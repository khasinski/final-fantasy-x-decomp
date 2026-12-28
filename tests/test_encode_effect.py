"""Round-trip both FFX dictionary formats with the disc reader."""
from pathlib import Path
import random
import shutil
import subprocess
import tempfile
import unittest

from tools.audit_overlays import decode
from tools.targets import ROOT


@unittest.skipUnless(shutil.which("cc"), "host compiler required")
class EncodeEffect(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(temp.cleanup)
        cls.encoder = Path(temp.name) / "encode"
        subprocess.run(["cc", "-std=c99", "-Wall", "-Wextra", "-Werror", "-O2",
                        ROOT / "tools/encode_effect.c", "-o", cls.encoder], check=True)

    def test_round_trip(self):
        rand = random.Random(17)
        for kind in (1, 2):
            window = 2048 if kind == 1 else 4096
            block = bytes(rand.randrange(256) for _ in range(window))
            for data in (b"x", b"xx", block, block * 3, b"abc" * 250,
                         b"A"*259 + b"B"*260 + b"C"*65535 + b"D"*65536):
                with self.subTest(kind=kind, size=len(data)):
                    result = subprocess.run([self.encoder, str(kind)], input=data,
                                            stdout=subprocess.PIPE, check=True).stdout
                    self.assertEqual(result[0], kind)
                    self.assertEqual(result[-1], 0)
                    self.assertEqual(decode(result), data)
                    if len(data) > window:
                        self.assertLess(len(result), len(data) * 0.6)
