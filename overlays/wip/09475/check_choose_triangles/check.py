"""Compare the original triangle selection to the EE build of its C reconstruction.

Run with a local BIOS, for example python3 check.py /path/to/bios.bin.
Pass --control to test detection of a changed selected triangle byte.
"""
import argparse
import importlib.util
from pathlib import Path
import shutil
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SHARED = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SHARED / "check.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)
HOOKS = (
    0x001038F8, 0x002B3DB0, 0x002DCE08, 0x002DCE38, 0x002DD128, 0x002DD318, 0x002EFD78, 0x01B01938, 0x01B02138, 0x01B039A8, 0x01B03EF8, 0x01B046E0, 0x01B06FF8, 0x01B07100,
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="ffx-triangles-") as dirname:
        temp = Path(dirname).resolve()
        for name in ("driver.c", "entry.s", "layout.ld"):
            shutil.copyfile(HERE / name, temp / name)
        shutil.copyfile(SHARED / "build.sh", temp / "build.sh")
        shutil.copyfile(ROOT / "overlays/group11/09475/ovl_09475_choose_triangles.c", temp / "trial.c")
        shutil.copyfile(ROOT / "overlays/triangle_selection.h", temp / "triangle_selection.h")
        overlay = ROOT / "build/overlay-audit/overlay-group11-file09475.bin"
        (temp / "original.bin").write_bytes(overlay.read_bytes()[0x22E0:0x284C])
        EE.compile_and_run(temp, args, 0x1B022E0, HOOKS, 400, 0xCD1)


if __name__ == "__main__":
    main()
