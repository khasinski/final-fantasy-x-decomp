"""Compare the two warp-grid packet builders with their retail implementations on the EE."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)
LAYOUTS = {9474: (0x16B0, 1400), 9632: (0x1360, 1400)}


def run(cid, args):
    folder = ROOT / f"overlays/group11/{cid:05}"
    header = (folder / f"ovl_{cid:05}_warp_grid.c").read_text().split('#include "../../warp_grid.inc.c"')[0]
    header += "#define GS_STATE D_006F2CE0\n"
    header += "#define Sg_GetDBuffDC func_0011A538\n#define Sg_PacketGetPtr func_001038F8\n"
    source = (ROOT / "overlays/warp_grid.inc.c").read_text()
    EE.compare(cid, args, *LAYOUTS[cid], header, source, "DRAW_WARP_GRID", set(),
               HERE / "driver.c", SUPPORT / "seeded_entry.s", 128, 0x11)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    parser.add_argument("--container", choices=LAYOUTS, type=int)
    args = parser.parse_args()
    for cid in ([args.container] if args.container else LAYOUTS):
        print(f"Overlay {cid}", flush=True)
        run(cid, args)
