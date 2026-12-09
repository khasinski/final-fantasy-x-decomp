"""Compare the original overlay sequence to the EE build of its C reconstruction.

Run with a local BIOS, for example python3 check.py /path/to/bios.bin.
Pass --control to test detection of a changed effect byte.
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
    0x1B02938, 0x1B03010, 0x1B03F48, 0x1B01628, 0x1B01500, 0x1B013D8,
    0x1B036D0, 0x1B04C78, 0x1B04D80, 0x1B044D8, 0x1B054F0, 0x1B05980,
    0x2DD038,
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="ffx-sequence-") as dirname:
        temp = Path(dirname).resolve()
        for name in ("driver.c", "entry.s", "layout.ld"):
            shutil.copyfile(HERE / name, temp / name)
        shutil.copyfile(SHARED / "build.sh", temp / "build.sh")
        shutil.copyfile(ROOT / "overlays/group11/09215/ovl_09215_sequence.c", temp / "trial.c")
        overlay = ROOT / "build/overlay-audit/overlay-group11-file09215.bin"
        (temp / "original.bin").write_bytes(overlay.read_bytes()[0xB58:0xF9C])
        EE.compile_and_run(temp, args, 0x1B00B58, HOOKS, 480, 0x219)


if __name__ == "__main__":
    main()
