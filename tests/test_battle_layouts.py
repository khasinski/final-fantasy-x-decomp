"""Check the battle, ATEL, message window and Sphere Grid offsets with the original 32-bit EE compiler."""
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

from tools.targets import REGISTRY
from tools.verify_target import CC, sections

ROOT = Path(__file__).resolve().parents[1]

# The script name, stat 337 and the start of the damage slots moved independently.
FIELDS = (
    "sizeof(BtlChr)", "sizeof(BattleChrParams)", "sizeof(BtlDamageSlot)",
    "offsetof(BtlChr, packetPending)", "offsetof(BtlChr, eternalRelife)",
    "offsetof(BtlChr, params.flags250)", "(u32)&BTL_REGEN_DAMAGE_FLAG((BtlChr *)0)",
    "offsetof(BtlChr, damage)", "offsetof(BtlChr, readPending)",
    "sizeof(BattleMessage)", "offsetof(GameState, battleMapNo)", "offsetof(GameState, messages.count)",
    "sizeof(MsShakeParam)", "sizeof(MsCameraTrack)", "offsetof(MsCameraState, slot)",
    "sizeof(MsCameraState)", "sizeof(MsScreen)",
    "sizeof(EvGameState)", "offsetof(EvGameState, script)", "sizeof(AtelMessageWindow)",
    "sizeof(TOMsgWindow)", "offsetof(TOMsgWindow, state)", "offsetof(TOMsgWindow, pageStart)",
    "offsetof(TOMsgWindow, slot)",
)
ATEL = (0x238, 0x48)
JP_ATEL = (0x22C, 0x3C)
WINDOW = (0x110, 0x2C, 0x84, 0xD0)
US_WINDOW = (0x104, 0x22, 0x78, 0xC4)
EARLY_WINDOW = (0xE4, 0x1C, 0x6C, 0xA4)
CAMERA = (0x24, 0x620, 0xC70, 0xDA0, 0x1C0)
LEGACY_CAMERA = (0xC, 0x5E0, 0xBF0, 0xD20, 0x190)
PAL = (0xC50, 0x1EC, 0x2D8, 0x3A, 0x3B, 0x250, 0xA9B, 0x434, 0xABD, 12, 0x1984, 0x2074)
US = (0xC40, 0x1E4, 0x2D8, 0x3A, 0x3B, 0x23C, 0x3BC, 0x42C, 0xAAD, 8, 0x197C, 0x205C)
EARLY = (0xBF0, 0x1A8, 0x2D0, 0x3A, 0x3B, 0x214, 0x38C, 0x3F0, 0xA61, 8, 0x197C, 0x205C)
JP = (0xBF0, 0x1A8, 0x2D0, 0x39, 0x3A, 0x214, 0x388, 0x3F0, 0xA61, 8, 0x197C, 0x2058)


@unittest.skipUnless(sys.platform == "linux" and (ROOT / CC).exists(), "requires the Linux EE compiler")
class BattleLayoutsTest(unittest.TestCase):
    def test_character_sound_and_save_fields(self):
        fields = (
            "offsetof(BtlChr, footSoundOn)", "offsetof(BtlChr, footSoundVariant)",
            "offsetof(BtlChr, condition.bytes.death)", "offsetof(BtlChr, sepIds)",
            "offsetof(BtlChr, soundReady)", "offsetof(BtlChr, params)",
            "offsetof(BattleChrParams, equipmentIds)", "offsetof(BattleChrParams, currentHp)",
            "offsetof(BattleChrParams, recoveryBattles)", "offsetof(BattleChrParams, overdriveMode)",
        )
        pal = (0xcf, 0xd0, 0xa8c, 0xb6c, 0xbec, 0x200, 0x52, 0x90, 0x198, 0x7b)
        us = (0xcf, 0xd0, 0xa84, 0xb5c, 0xbdc, 0x200, 0x3e, 0x7c, 0x184, 0x67)
        early = (0xcf, 0xd0, 0xa38, 0xb10, 0xb90, 0x200, 0x16, 0x54, 0x15c, 0x3f)
        self.check_offsets(fields, {
            **dict.fromkeys(("pal", "intl", "jp-intl"), pal),
            **dict.fromkeys(("usa", "oct26"), us),
            **dict.fromkeys(("jp", "sep28", "opm", "eudemo", "eubeta"), early),
        })

    def test_release_offsets(self):
        expected = {
            **dict.fromkeys(("pal", "intl", "jp-intl"), PAL + CAMERA + ATEL + (44,) + WINDOW),
            **dict.fromkeys(("usa", "oct26"), US + LEGACY_CAMERA + ATEL + (44,) + US_WINDOW),
            "sep28": EARLY + LEGACY_CAMERA + ATEL + (44,) + EARLY_WINDOW,
            **dict.fromkeys(("opm", "eudemo", "eubeta"), EARLY + LEGACY_CAMERA + ATEL + (40,) + EARLY_WINDOW),
            "jp": JP + LEGACY_CAMERA + JP_ATEL + (40,) + EARLY_WINDOW,
        }
        self.check_offsets(FIELDS, expected)
        controller = ("sizeof(TkControlerHist)", "sizeof(TkControler)", "offsetof(TkControler, head)",
                      "offsetof(TkControler, state)", "offsetof(TkControler, actAlign)",
                      "offsetof(EvGameState, subA4)")
        self.check_offsets(controller, {
            **dict.fromkeys(expected, (32, 192, 156, 159, 176, 164)),
            "jp": (28, 168, 139, 142, 152, 152),
        })
        glyph = ("sizeof(TOGlyphInfo)", "offsetof(TOGlyphInfo, clut)", "offsetof(TOGlyphInfo, u0)",
                 "offsetof(TOGlyphInfo, width)", "offsetof(TOGlyphInfo, offsetY)",
                 "offsetof(TOGlyphInfo, marks)")
        self.check_offsets(glyph, {
            **dict.fromkeys(("pal", "intl", "jp-intl", "usa", "oct26"), (32, 4, 6, 16, 14, 22)),
            **dict.fromkeys(("jp", "sep28", "opm", "eudemo", "eubeta"), (16, 3, 4, 12, 14, 15)),
        }, header="ffx/menu_caption.h")

    def test_sphere_grid_offsets(self):
        fields = (
            "sizeof(AbmNode)", "sizeof(AbmGridPoint)", "offsetof(AbmGridPoint, radius)",
            "offsetof(AbmGridPoint, nodeIndex)", "offsetof(AbmGridPoint, placement)",
            "offsetof(AbmWork, points)", "offsetof(AbmWork, gridToScreen)",
            "offsetof(AbmWork, textAlpha)", "offsetof(AbmWork, pulseLevel)",
            "ABM_WORK_ADDR", "ABM_MENU_ADDR", "ABM_SAMPLE_ADDR",
        )
        pal = (40, 80, 60, 68, 78, 0x11090, 0x113D0, 0x11569, 0x11575, 0x1E6D0A0, 0x1E6A998, 0x1E52998)
        us = (36, 80, 60, 68, 78, 0x10090, 0x103D0, 0x10569, 0x10575, 0x1E6E0A0, 0x1E6B998, 0x1E53998)
        early = (36, 80, 52, 60, 70, 0xFF40, 0x10280, 0x10419, 0x10425, 0x1E6E1F0, 0x1E6BAE8, 0x1E53AE8)
        self.check_offsets(fields, {
            **dict.fromkeys(("pal", "intl", "jp-intl"), pal),
            **dict.fromkeys(("usa", "oct26"), us),
            **dict.fromkeys(("jp", "sep28", "opm", "eudemo", "eubeta"), early),
        })

    def check_offsets(self, fields, expected, header="ffx/types.h"):
        with tempfile.TemporaryDirectory() as directory:
            src = Path(directory) / "probe.c"
            obj = src.with_suffix(".o")
            src.write_text(f'#include "{header}"\nu32 probe[] = {{' + ", ".join(fields) + '};\n')
            for key, values in expected.items():
                with self.subTest(target=key):
                    layout = REGISTRY[key].get("layout", key)
                    config = json.loads((ROOT / "config/targets" / (layout + ".json")).read_text())
                    defines = ["FFX_TARGET_" + key.upper().replace("-", "_"), *config.get("defines", [])]
                    subprocess.run([CC, "-O2", "-G0", "-g0", "-Iinclude", "-c", src, "-o", obj,
                                    *["-D" + d for d in defines]], cwd=ROOT, check=True)
                    data = sections(obj.read_bytes())[".data"][1]
                    offsets = struct.unpack_from(f"<{len(fields)}I", data)
                    self.assertEqual(len(values), len(fields))
                    self.assertEqual(dict(zip(fields, offsets)), dict(zip(fields, values)))
