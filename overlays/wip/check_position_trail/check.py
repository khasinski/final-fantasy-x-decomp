"""Compare the rotating trail controller with retail in 128 seeded EE scenarios."""
import argparse
import importlib.util
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)


def run(args):
    source = (ROOT / "overlays/wip/09556/ovl_09556_position_trail.c").read_text()
    source = source.replace("func_01B04470", "UPDATE_TRAIL").replace("KeVu0VecLen", "PATH_LENGTH")
    source = source.replace("eff_sin_t", "SIN_TABLE")
    header = "#define UPDATE_TRAIL func_01B04470\n#define PATH_LENGTH func_00282A80\n#define SIN_TABLE D_004F4610\n"
    for address in ("01B00048", "01B008E4", "01B00760", "01B00810", "01B00850"):
        header += f"#define STORAGE_{address} D_{address}\n"
    with tempfile.TemporaryDirectory() as temp:
        types = Path(temp) / "trail_types.h"
        types.write_text(source[:source.index("void UPDATE_TRAIL(")])
        EE.compare(9556, args, 0x4470, 1904, header, source, "UPDATE_TRAIL", set(),
                   HERE / "driver.c", SUPPORT / "seeded_entry.s", 128, 0x11, includes=[types])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path,
                        default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    run(parser.parse_args())
