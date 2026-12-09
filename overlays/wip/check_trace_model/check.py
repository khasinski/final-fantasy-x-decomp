"""Compare the two model intersection routines with their retail implementations on the EE."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)
LAYOUTS = {9194: (0xA998, 908), 9647: (0xA288, 908)}


def run(cid, args):
    folder = ROOT / f"overlays/wip/{cid:05}"
    header = (folder / f"ovl_{cid:05}_trace_model.c").read_text().split('#include "../trace_model.inc.c"')[0]
    source = (ROOT / "overlays/wip/trace_model.inc.c").read_text()
    EE.compare(cid, args, *LAYOUTS[cid], header, source, "TRACE_MODEL", set(),
               HERE / "driver.c", SUPPORT / "seeded_entry.s", 128, 0x11,
               includes=(HERE.parent / "textured_mesh_geometry.h",))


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
