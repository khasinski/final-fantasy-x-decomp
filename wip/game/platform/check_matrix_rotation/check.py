"""Compare the three EE rotation routines and their composition with the PAL executable."""
import argparse
import importlib.util
from pathlib import Path
import shutil
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
SUPPORT = ROOT / "wip/game/op/check_002CBCC0"
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "check.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="ffx-rotation-") as directory:
        temp = Path(directory).resolve()
        shutil.copyfile(SUPPORT / "build.sh", temp / "build.sh")
        shutil.copyfile(HERE / "driver.c", temp / "driver.c")
        code = (HERE.parent / "matrix_rotation.c").read_text()
        resident = (ROOT / "src/game/platform/ffx_2DCE38.c").read_text()
        wrapper = resident[resident.index("void func_002DD3C0("):resident.index("void func_002DD410(")]
        (temp / "trial.c").write_text(code + "\n" + wrapper)
        rom = (ROOT / "baserom/SCES_504.90").read_bytes()
        (temp / "original.bin").write_bytes(rom[0x1de150:0x1de410])
        (temp / "entry.s").write_text((SUPPORT / "seeded_entry.s").read_text() + """
.text
.balign 16
.globl retail_coefficients
retail_coefficients:
    .incbin "/work/baserom/SCES_504.90", 0x467300, 16
""")
        (temp / "layout.ld").write_text("""
ENTRY(_start)
SECTIONS {
    . = 0x100000; .start : { /tmp/job/entry.o(.text) }
    . = 0x2dd150; .original : { *(.original) }
    . = 0x800000; .text : { *(.text*) } .rodata : { *(.rodata*) }
    .data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }
    func_002DD150 = 0x2dd150;
    original_z = 0x2dd1c8; original_x = 0x2dd270;
    original_y = 0x2dd318; original_all = 0x2dd3c0;
}
""")
        EE.compile_and_run(temp, args, 0x2dd150, (), 768, 16)


if __name__ == "__main__":
    main()
