"""Compare the two mesh bounds routines with their retail implementations on the EE."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)
LAYOUTS = {9206: (0x1550, 1204), 9630: (0x1300, 1204)}


def run(cid, args):
    source = (ROOT / "overlays/group11/09206/ovl_09206_mesh_bounds.c").read_text()
    source = source.replace("func_01B01550(", "MESH_BOUNDS(")
    header = "#define MESH_BOUNDS func_01B01550\n"
    if cid == 9630:
        wrapper = (ROOT / "overlays/group11/09630/ovl_09630_mesh_bounds.c").read_text()
        header = wrapper.split("#include")[0].replace("func_01B01550 ", "MESH_BOUNDS ")
    EE.compare(cid, args, *LAYOUTS[cid], header, source, "MESH_BOUNDS", set(),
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
