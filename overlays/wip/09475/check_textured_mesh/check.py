"""Compare the original textured mesh to the EE build of its C reconstruction.

Run with a local BIOS, for example python3 check.py /path/to/bios.bin.
Pass --control to test detection of a changed packet byte.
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
    0x001038F8, 0x002DA610, 0x002DB6D8, 0x002DBA28, 0x01B05078,
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    parser.add_argument("--source", type=Path, default=HERE.parent / "ovl_09475_textured_mesh.c")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="ffx-mesh-") as dirname:
        temp = Path(dirname).resolve()
        for name in ("driver.c", "entry.s", "layout.ld"):
            shutil.copyfile(HERE / name, temp / name)
        shutil.copyfile(SHARED / "build.sh", temp / "build.sh")
        shutil.copyfile(args.source, temp / "trial.c")
        overlay = ROOT / "build/overlay-audit/overlay-group11-file09475.bin"
        (temp / "original.bin").write_bytes(overlay.read_bytes()[0xCA8:0x1424])
        EE.compile_and_run(temp, args, 0x1B00CA8, HOOKS, 480, 0x38)


if __name__ == "__main__":
    main()
