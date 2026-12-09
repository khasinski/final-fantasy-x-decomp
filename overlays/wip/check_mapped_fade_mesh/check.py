"""Inside ffx-decomp, link the mapped renderers and compare their face paths with retail."""
from pathlib import Path
import re
import struct
import subprocess
import tempfile

from packets import prog, verify_paths

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
BASE = 0x01B00000


def run(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def disassemble(blob, address):
    return run("mipsel-linux-gnu-objdump", "-Dz", "-b", "binary", "-mmips:5900",
               "-EL", f"--adjust-vma={address:#x}", blob)


def link_renderer(cid, offset, tmp):
    unit, fixed, script, elf, blob = [tmp / name for name in
                                     ("unit.o", "fixed.o", "unit.ld", "unit.elf", "unit.bin")]
    source = HERE.parent / f"{cid:05d}/ovl_{cid:05d}_draw_mapped_fade_mesh.c"
    run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-c", "-O2", "-G0", "-g0",
        "-Iinclude", source, "-o", unit)
    run("mipsel-linux-gnu-objcopy", unit, fixed)
    symbols = []
    for line in run("mipsel-linux-gnu-nm", "-u", fixed).splitlines():
        name = line.split()[-1]
        assert re.fullmatch(r"(?:func|D)_[0-9A-Fa-f]{8}", name), name
        symbols.append(f'{name} = 0x{name.split("_")[1]};')
    script.write_text(f"SECTIONS {{ . = {BASE+offset:#x}; .text : {{ *(.text) }} /DISCARD/ : {{ *(*) }} }}\n"
                      + "\n".join(symbols))
    run("mipsel-linux-gnu-ld", "-EL", "-T", script, fixed, "-o", elf)
    run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
    return blob


def words(data):
    return [word for word, in struct.iter_unpack("<I", data)]


def distance(original, compiled):
    previous = list(range(len(compiled) + 1))
    for i, word in enumerate(original, 1):
        row = [i]
        for j, other in enumerate(compiled, 1):
            row.append(min(previous[j] + 1, row[-1] + 1, previous[j-1] + (word != other)))
        previous = row
    return previous[-1]


def main():
    with tempfile.TemporaryDirectory() as name:
        tmp = Path(name)
        programs = []
        for cid, offset, size in ((9044, 0x7518, 2572), (9065, 0x7938, 2568), (9335, 0x73A8, 2500)):
            packed = (ROOT / f"build/overlay-audit/overlay-group11-file{cid:05d}.bin").read_bytes()
            retail = tmp / "retail.bin"
            retail.write_bytes(packed[offset:offset+size])
            linked = link_renderer(cid, offset, tmp)
            print(f"{cid:05d} linked instruction LEV {distance(words(retail.read_bytes()), words(linked.read_bytes()))}")
            layout = "compact" if cid == 9335 else f"{cid:05d}"
            programs.append((layout + " retail", prog(disassemble(retail, BASE + offset))))
            programs.append((layout + " C", prog(disassemble(linked, BASE + offset))))
        verify_paths(programs)


if __name__ == "__main__":
    main()
