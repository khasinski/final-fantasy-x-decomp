"""Compare the model bounds routine with the retail overlay and retail matrix multiply."""
import argparse
import importlib.util
import shutil
import struct
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "check.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)


def resident_code(address, size):
    elf = (ROOT / "baserom/SCES_504.90").read_bytes()
    offset, = struct.unpack_from("<I", elf, 28)
    stride, count = struct.unpack_from("<HH", elf, 42)
    for i in range(count):
        kind, pos, addr, _, length = struct.unpack_from("<5I", elf, offset + i * stride)
        if kind == 1 and addr <= address and address + size <= addr + length:
            start = pos + address - addr
            return elf[start:start + size]
    raise ValueError(f"No loadable section for {address:#x}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="ffx-bounds-") as directory:
        temp = Path(directory).resolve()
        for name in ("entry.s", "layout.ld", "driver.c"):
            shutil.copyfile(HERE / name, temp / name)
        shutil.copyfile(SUPPORT / "build.sh", temp / "build.sh")
        shutil.copyfile(HERE.parent / "ovl_09044_model_bounds.c", temp / "trial.c")
        overlay = ROOT / "build/overlay-audit/overlay-group11-file09044.bin"
        (temp / "original.bin").write_bytes(overlay.read_bytes()[0x2F68:0x3078])
        (temp / "multiply.bin").write_bytes(resident_code(0x2B56D8, 0x78))
        EE.compile_and_run(temp, args, 0x1B02F68, (0x2B56D8,), 128, 16)


if __name__ == "__main__":
    main()
