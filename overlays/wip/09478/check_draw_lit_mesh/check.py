"""Compare lit triangle GIF packets with retail EE code."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)
LAYOUTS = {9478: 0x3AF0, 9654: 0x36B0}


def run(cid, args):
    start = LAYOUTS[cid]
    folder = ROOT / "overlays"
    wrapper = folder / "group11" / f"{cid:05}/ovl_{cid:05}_draw_lit_mesh.c"
    header = wrapper.read_text().split('#include "../../draw_lit_mesh.inc.c"')[0]
    src = (folder / "draw_lit_mesh.inc.c").read_text()
    EE.compare(cid, args, start, 1692, header, src, "DRAW_LIT_MESH", set(), HERE / "driver.c",
               HERE / "entry.s", 576, 16, includes=(ROOT / "overlays/point_projection.h",))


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
