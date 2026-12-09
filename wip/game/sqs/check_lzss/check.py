"""Compare the resident LZSS decoders on the EE with a local BIOS."""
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="ffx-lzss-") as directory:
        temp = Path(directory).resolve()
        shutil.copyfile(SHARED / "build.sh", temp / "build.sh")
        shutil.copyfile(HERE / "driver.c", temp / "driver.c")
        shutil.copyfile(HERE.parent / "lzss.c", temp / "trial.c")
        original = (ROOT / "baserom/SCES_504.90").read_bytes()
        (temp / "original.bin").write_bytes(original[0x156A08:0x157098])
        (temp / "entry.s").write_text(
            # DEBT(FAKE): The generated test entry stub uses .set noreorder and supplies its branch delay slots.
            ".set noreorder\n.text\n.globl _start\n_start:\n"
            "lui $sp,0x1fe\njal runTests\nnop\n1: b 1b\nnop\n"
            '.section .original,"ax",@progbits\n.incbin "/tmp/job/original.bin"\n'
        )
        (temp / "layout.ld").write_text(
            "ENTRY(_start)\nSECTIONS {\n"
            ". = 0x100000; .start : { /tmp/job/entry.o(.text) }\n"
            ". = 0x255a08; .orig : { *(.original) }\n"
            ". = 0x800000; .text : { *(.text*) } .rodata : { *(.rodata*) } "
            ".data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }\n"
            "original2k = ABSOLUTE(0x255a08); original4k = ABSOLUTE(0x255b80);\n"
            "stream2k = ABSOLUTE(0x255cf8); stream4k = ABSOLUTE(0x255ec8);\n}\n"
        )
        EE.compile_and_run(temp, args, 0x255A08, (), 256, 4607)
        if not args.control:
            print("8192 paired inputs across four LZSS decoders")


if __name__ == "__main__":
    main()
