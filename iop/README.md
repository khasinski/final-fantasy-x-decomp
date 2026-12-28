# IOP Sound Driver (`IOPSOUND.IRX`) Decompilation

`IOPSOUND.IRX` (`IopSoundDriver` v2.20) is the sole game-custom IOP module in Final Fantasy X PAL (`SCES_504.90`). All other 24 IOP modules on the disc are Sony PS2 SDK drivers.

## Binary Layout (`baserom/IOPSOUND.IRX`)

- **`.text`**: `0x000000..0x016080` (`90,240 B`)
  - **Decompilable code**: `0x000000..0x015d10` (`89,360 B`, `422` functions)
  - **IOP import stub tables**: `0x015d10..0x016080` (`880 B`, `12` libraries, `67` callable stubs + `8 B` alignment padding)
- **`.rodata`**: `0x016080..0x016cb0` (`3,120 B`)
- **`.data`**: `0x016cb0..0x0192f0` (`9,792 B`)
- **`.sbss`**: `0x0192f0..0x0193b4` (`196 B`)
- **`.bss`**: `0x0193c0..0x122670` (`1,086,128 B`)

## Extracting `baserom/IOPSOUND.IRX`

`IOPSOUND.IRX` is stored in the ISO9660 root of the PAL disc image (`baserom/Final Fantasy X (Europe, Australia).iso`, LBA `2706`, `141,425` bytes, SHA-256 `2d70ed6a16d4...`). Place the extracted file at `baserom/IOPSOUND.IRX`.

## Compiler Toolchain

Units are compiled with the period Sony PS2 IOP GCC 2.8.1 compiler (`tools/cc/iop-gcc2.8.1/bin/iop-gcc -O2 -G0`), assembled with the unmodified period GNU `binutils 2.9.1` MIPS R3000A assembler ([`tools/cc/iop-as-2.9/as`](../tools/cc/iop-as-2.9/README.md) `-EL -mcpu=r3000 -G0`, zero `.s` post-processing), and linked with `mipsel-linux-gnu-ld -EL` inside the `ffx-decomp` Docker container.

The full verifier also assembles the 67 SDK import stubs and their 12 library headers from `iop/iopsound/imports.S`. The library versions and ordinals in `imports.inc` also provide the C declarations.

## Complete module verification

The verifier compares every byte of each rebuilt IRX with the extracted file
and prints its SHA-256. The same six builds cover ten releases.

| Version | Releases | `.text` bytes | `.rodata` bytes | `.data` bytes | IRX bytes |
|---|---|---:|---:|---:|---:|
| 0x136 | jp | 86,784 | 3,152 | 9,728 | 136,465 |
| 0x20b | opm | 88,736 | 3,120 | 9,744 | 139,361 |
| 0x20d | sep28 | 88,992 | 3,248 | 9,744 | 140,073 |
| 0x212 | eudemo, eubeta | 90,832 | 3,312 | 9,808 | 143,185 |
| 0x213 | oct26 | 89,984 | 2,928 | 9,792 | 140,785 |
| 0x214 | pal, usa, intl, jp-intl | 90,240 | 3,120 | 9,792 | 141,425 |

`irx.py` combines the linked code and import tables with the following
inputs. Its builder takes no reference file.

- `driver_messages.py` emits the aligned diagnostic strings, module name
  and build timestamp for each release.
- `driver_data.py` generates the sine, pitch and stereo gain tables. It
  includes the shared random permutation and resolves the sequence, RPC
  and thread tables against compiled function definitions and the
  corresponding data symbols.
- Object relocations retain assembler order in `.rel.text`. Each initialized
  pointer contributes an entry to `.rel.data`.
- The packer computes the module record, ELF headers, segment sizes,
  section names, padding and stripped symbol tables. The linker sizes for
  `.sbss` and `.bss` reserve memory without adding file bytes.

## Usage (`iop/verify_iopsound.py`)

```bash
# Scan baserom/IOPSOUND.IRX and regenerate iop/iopsound/funcs.tsv
python3 iop/verify_iopsound.py --scan

# Disassemble a function with resolved HI16/LO16/R_MIPS_26 targets and .rodata strings
python3 iop/verify_iopsound.py --disasm func_015C94
python3 iop/verify_iopsound.py --disasm 0x015aa0

# List registered units
python3 iop/verify_iopsound.py --list

# Verify all C units, SDK imports and the complete PAL IRX
python3 iop/verify_iopsound.py

# Check every extracted release and compile each distinct module once
make verify-targets-iop

# Verify a single unit
python3 iop/verify_iopsound.py --unit iop_015c94

# Print a side-by-side instruction diff for a unit
python3 iop/verify_iopsound.py --diff iop_015c94
```

## Earlier releases

Run `make verify-target-iop TARGET=oct26` or select another extracted release.
The OPM demo, September 28 alpha and October 26 preview each include 848 bytes
of imports. The European demo and beta share a driver with 896 bytes of
imports, a logging thread, DMA diagnostics and different volume rounding.

The original Japanese driver (0x136) matches all 86,784 bytes of `.text`.
Its 181 C units contain 406 functions and account for 85,864 bytes. The
verifier also checks 72 bytes of zero alignment and 848 bytes of SDK imports.
Run `make verify-target-iop TARGET=jp` to reproduce this result.

The Japanese track layout omits the halfword at PAL offset 0x128, shifting
the following fields by two bytes while preserving the 316-byte stride.
The driver calls libsd directly for transfers, counts wave DMA completions
and uses a hardware interrupt to refill streaming buffers. The linker maps
four shared transfer function names to the assembled libsd stubs for ordinals
17, 18, 19 and 26 and verifies the import addresses. The IRQ callback
in `iop_s4_00dac4.c` uses a JP-only register binding for the initial SPU
core offset, marked `DEBT(REG)`. The callback logic is shared C.

For earlier drivers, `iop/iopsound/layouts/<version>.json` pins the IRX
SHA-256, compiled byte count, unit addresses, external symbols and units
that redirect `sysmem.Kprintf` calls to `stdio.printf`. The European demo
and beta use both imports, sometimes in the same unit. The verifier compiles
the shared sources with `IOP_SOUND_EARLY` and `IOP_SOUND_VERSION`, checks
each object's relocation types and offsets, then links the selected objects
with the versioned SDK stubs and compares the resulting ranges byte for byte.
Only layouts covering the full code section proceed to the whole-file check.

After changing a variant, regenerate its layout in the build container with
`python3 -B -m iop.port_sound baserom/oct26/IOPSOUND.IRX`. Discovery matches
whole objects, resolves only consistent relocation targets and checks the
linked output before writing a layout. Normal verification uses fixed
addresses. Neither operation updates the PAL progress report.
