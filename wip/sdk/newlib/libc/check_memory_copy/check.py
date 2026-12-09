"""Compare EE memory copies and bounded string functions with their original routines."""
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
    parser.add_argument("--only", choices=("memcpy", "memmove", "strncpy", "strncmp", "strcmp"))
    args = parser.parse_args()
    rom = (ROOT / "baserom/SCES_504.90").read_bytes()
    for name, address, length, scenarios in (
        ("memcpy", 0x2EEF1C, 176, 1),
        ("memmove", 0x2EEFCC, 260, 4),
        ("strncpy", 0x2F0C10, 444, 4),
        ("strcmp", 0x2F05E8, 324, 8),
        ("strncmp", 0x2F0A58, 440, 8),
    ):
        if args.only and args.only != name:
            continue
        with tempfile.TemporaryDirectory(prefix=f"ffx-{name}-") as directory:
            temp = Path(directory).resolve()
            shutil.copyfile(SHARED / "build.sh", temp / "build.sh")
            string_case = name in ("strncpy", "strncmp", "strcmp")
            driver = {"strcmp": "strncmp_driver.c", "strncmp": "strncmp_driver.c",
                      "strncpy": "strncpy_driver.c"}.get(name, "driver.c")
            shutil.copyfile(HERE / driver, temp / "driver.c")
            (temp / "trial.compiler").write_text("tools/cc/ee-gcc2.96/bin/ee-gcc\n")
            if name == "strncmp":
                source = ROOT / "src/sdk/newlib/libc/strncmp.c"
                flags = ("-falign-functions=4 -falign-loops=4 -falign-jumps=8 "
                         "-fno-schedule-insns -fno-gcse")
            elif name == "strcmp":
                source = HERE.parent / "func_002F05E8.c"
                (temp / "trial.compiler").write_text("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc\n")
                flags = "-malign-functions=2 -malign-loops=2 -fno-schedule-insns -fno-schedule-insns2"
            elif name == "strncpy":
                source = ROOT / "src/sdk/newlib/libc/strncpy.c"
                flags = ("-falign-functions=4 -falign-loops=8 -falign-jumps=4 "
                         "-fno-schedule-insns -fno-schedule-insns2")
            else:
                source = ROOT / "src/sdk/newlib/libc/libc_2EEF1C.c"
                flags = ("-falign-functions=4 -falign-loops=4 -falign-jumps=4 "
                         "-fno-strength-reduce -fno-schedule-insns -fno-schedule-insns2")
            shutil.copyfile(source, temp / "trial.c")
            extra = "-DCHECK_STRCMP\n" if name == "strcmp" else ""
            (temp / "driver.cflags").write_text(f"-Dtrial=func_{address:08X}\n-DSCENARIOS={scenarios}\n{extra}")
            (temp / "trial.cflags").write_text("\n".join(flags.split()) + "\n")
            off = address - 0xFF000
            (temp / "original.bin").write_bytes(rom[off:off + length])
            (temp / "entry.s").write_text(
                # DEBT(FAKE): The generated test entry stub uses .set noreorder and supplies its branch delay slots.
                ".set noreorder\n.text\n.globl _start\n_start:\n"
                "lui $sp,0x1fe\njal runTests\nnop\n1: b 1b\nnop\n"
                '.section .original,"ax",@progbits\n.incbin "/tmp/job/original.bin"\n'
            )
            (temp / "layout.ld").write_text(
                "ENTRY(_start)\nSECTIONS {\n"
                ". = 0x100000; .start : { /tmp/job/entry.o(.text) }\n"
                f". = {address:#x}; .orig : {{ *(.original) }}\n"
                ". = 0x800000; .text : { *(.text*) } .rodata : { *(.rodata*) } "
                ".data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }\n"
                f"original = ABSOLUTE({address:#x});\n}}\n"
            )
            EE.compile_and_run(temp, args, address, (), 256, 191 if string_case else 511)
            print(f"{name}: {256 * (64 if string_case else 32) * scenarios} paired inputs")


if __name__ == "__main__":
    main()
