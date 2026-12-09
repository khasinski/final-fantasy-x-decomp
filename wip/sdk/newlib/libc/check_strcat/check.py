"""Check strcat's output, return pointer, guards and 128-bit saved register on the EE.

Run with a local BIOS, for example python3 check.py /path/to/bios.bin.
Pass --control to inject a difference in the high word of the recorded register.
"""
import argparse
import importlib.util
from pathlib import Path
import shutil
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[4]
SHARED = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SHARED / "check.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="ffx-strcat-") as directory:
        temp = Path(directory).resolve()
        for name in ("driver.c", "entry.s", "layout.ld"):
            shutil.copyfile(HERE / name, temp / name)
        shutil.copyfile(SHARED / "build.sh", temp / "build.sh")
        shutil.copyfile(ROOT / "src/sdk/newlib/libc/strcat.c", temp / "trial.c")
        (temp / "trial.compiler").write_text("tools/cc/ee-gcc2.96/bin/ee-gcc\n")
        (temp / "trial.cflags").write_text("-falign-functions=4\n-falign-loops=4\n-falign-jumps=4\n-fno-schedule-insns\n")
        original = (ROOT / "baserom/SCES_504.90").read_bytes()
        # Include the original strcpy called by both implementations.
        (temp / "original.bin").write_bytes(original[0x1F132C:0x1F1840])
        EE.compile_and_run(temp, args, 0x2F032C, (), 16 * 56, 236)


if __name__ == "__main__":
    main()
