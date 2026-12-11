"""Compare mesh transforms, bounds, triangle indices and lighting with retail EE code."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "overlay_fixture.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)
LAYOUTS = {9478: 0x33D0, 9654: 0x2F90}


def run(cid, args):
    start = LAYOUTS[cid]
    folder = ROOT / f"overlays/group11/{cid:05}"
    wrapper = folder / f"ovl_{cid:05}_light_model.c"
    header = wrapper.read_text().split('#include "../../light_model.inc.c"')[0]
    src = (ROOT / "overlays/light_model.inc.c").read_text()
    EE.compare(cid, args, start, 1376, header, src, "LIGHT_MODEL", set(), HERE / "driver.c",
               SUPPORT / "seeded_entry.s", 128, 16)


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
