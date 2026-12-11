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
python3 iop/sdk/verify_sdk.py --gen-tables ATAD.IRX 0x1a30:0x1a90   # a table between two code units
```

Sony's objects have `.text` aligned to 16 bytes, so every source unit starts on a 16-byte boundary (an `incbin`
range continues where the previous unit ended; `"align"` in a unit overrides the default). `"cflags"` in a unit
replaces the default `-O2 -G0`.

`.rodata`, `.data` and `.bss` of every unit are aligned to 16 bytes as well. Common symbols (uninitialised
globals) go after every unit's `.bss`; those of up to 8 bytes land in `.sbss` when the original has one
(Sony's ld ran with the default `-G 8` even though the code was compiled with `-G0`).

The `.data` section starts with an SDK build tag such as `"PsIIeesync  2340"`. The `ModuleInfo` record that
the IOP loader reads, `{name, version}`, is defined in C.
