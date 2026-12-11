"""Exercise the scene's frame gates, target averaging and release calls on the EE."""
import argparse
import importlib.util
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    args = parser.parse_args()
    source = (ROOT / "overlays/group11/09431/ovl_09431_01b1dee0.c").read_text()
    types, source = source.split("extern u8 D_01B00B08", 1)
    source = ("extern u8 D_01B00B08" + source).replace("func_01B1DEE0(", "SCENE(")
    header = types + "\n#define SCENE func_01B1DEE0\n"
    header += "#define MsGetChrBtlPos func_001B72F0\n#define MsEffectGetTargetFlag func_001CE920\n"
    for symbol in sorted(set(re.findall(r"D_[0-9A-F]{8}", source))):
        header += f"#define LOCAL_{symbol[2:]} {symbol}\n"
    EE.compare(9431, args, 0x1DEE0, 1348, header, source, "SCENE", set(),
               HERE / "driver.c", SUPPORT / "seeded_entry.s", 128, 0x11,
               includes=(ROOT / "overlays/vector_ops.h",))


if __name__ == "__main__":
    main()
