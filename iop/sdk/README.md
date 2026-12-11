# Sony SDK IOP modules

The 24 Sony SDK modules on the disc: 9 standalone `.IRX` files and 15 modules inside `IOPRP234.IMG`.
They are built with the same compiler as `IOPSOUND.IRX`, `tools/cc/iop-gcc2.8.1 -O2 -G0`, and the same
assembler, `tools/cc/iop-as-2.9/as -EL -mcpu=r3000 -G0`. Sony's build also passed **`-g`** to the assembler.
Without it, gas fills the delay slot of a `j` that follows an `la` macro, where the retail code has a `nop`.

Each module has a directory `iop/sdk/<module>/` with a `module.json`. Its units are C files, assembly
(`.S`: export and import tables, data tags, genuinely handwritten code) and `incbin` ranges of not yet
decompiled `.text`. `iop/sdk/verify_sdk.py` links the units at the original section addresses. It then
compares `.text`, `.rodata` and `.data` byte for byte, and the relocations of every unit that comes from source.

```sh
python3 iop/sdk/verify_sdk.py                  # all modules (inside the ffx-decomp container)
python3 iop/sdk/verify_sdk.py EESYNC --diff
python3 iop/sdk/verify_sdk.py --extract        # build/iopsdk/<MODULE>.irx from the ISO (host)
python3 iop/sdk/verify_sdk.py --gen-tables EESYNC 0x190 > iop/sdk/eesync/tables.S
```

Sony's objects have 16-byte aligned sections, so a module made of several objects has padding between them.
`"align": 16` in `module.json` pads every unit's `.text`, `.rodata`, `.data` and `.bss` to that boundary.
Uninitialised non-static globals are commons: the linker puts them after every unit's `.bss` (16-byte aligned
when larger than 8 bytes), and the ones of at most 8 bytes in `.sbss` even though the code is `-G0`
(LOADFILE's `heap_last_*`). A variable that has to land there must not be `static`.

The kernel's LOADCORE is linked differently: its `.bss` is not padded between objects, so its `module.json`
has `"bss_align": 4`. It also uses the symbols of Sony's link script, which the verifier's link script provides
for every module: `_ftext`, `_etext`, `_end` and `_gp` (start of `.sbss`/`.bss` + 0x7ff0).

`"align_data"` replaces `"align"` for `.data` and `.bss` (HDD.IRX: 16; STDIO and THREADMAN: 0, unpadded `.data`).
`--gen-tables MODULE START --end END` generates a table that sits in the middle of `.text`.

The `.data` section starts with an SDK build tag such as `"PsIIeesync  2340"`. The `ModuleInfo` record that
the IOP loader reads, `{name, version}`, is defined in C.
