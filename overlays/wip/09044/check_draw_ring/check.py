"""Compare ring particle updates and GIF packet banks on the EE."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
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
    header = "#define DRAW_RING func_01B06D28\n#define CONTEXT D_003F395C\n"
    source = (ROOT / "overlays/group11/09044/ovl_09044_draw_ring.c").read_text().replace("func_01B06D28", "DRAW_RING")
    EE.compare(9044, args, 0x6D28, 680, header, source, "DRAW_RING", set(),
               HERE / "driver.c", SUPPORT / "seeded_entry.s", 128, 16, cflags=("-malign-loops=2",))


if __name__ == "__main__":
    main()
