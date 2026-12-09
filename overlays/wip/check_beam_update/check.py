"""Compare the beam update with its retail implementation on the EE."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)


def run(args):
    source = (ROOT / "overlays/wip/09053/ovl_09053_beam_update.c").read_text()
    source = source.replace("func_01B00F30", "UPDATE_BEAM")
    header = "#define UPDATE_BEAM func_01B00F30\n"
    for name in ("01B05B58", "01B007A0", "01B05B60"):
        header += f"#define STORAGE_{name} D_{name}\n"
    EE.compare(9053, args, 0xF30, 1268, header, source, "UPDATE_BEAM", set(),
               HERE / "driver.c", SUPPORT / "seeded_entry.s", 128, 0x11,
               cflags=("-Ioverlays/wip/09053",))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    run(parser.parse_args())
