# Source Tree Layout

The repository is organized into resident ELF translation units (`src/game/` and `src/sdk/`) and EE battle-effect overlays (`overlays/`).

- **`src/game/`**: Game subsystems shared with the HD ports (character, event VM, battle, menu, rendering, particle, audio, and platform glue).
- **`src/sdk/`**: Sony PS2 SDK libraries (`libgraph`, `libdma`, `libpad`, `libmc`, `libcdvd`, `libipu`, `libkernl`), `newlib` (`libc`, `libm`), and `libgcc`.
- **`overlays/group11/<reference>/`**: Matching overlay C sources and their `units.json` manifests, grouped by reference container. Shared units list all their containers in the manifest.
- **`overlays/wip/<reference>/`**: Local unverified drafts, git-ignored and excluded from progress. See the [overlay guide](../overlays/README.md).

## Resident ELF Address Map

The link order of the resident executable (`SCES_504.90`) is defined in `config/units.txt`. Game and SDK regions interleave around `0x002D9730..0x002DDB48`:

| `.text` Range | Tree | Description |
|---|---|---|
| `0x00100000..0x001000C8` | `src/sdk/crt0.S` | EE startup and exit stubs |
| `0x001000C8..0x00100108` | `src/game/main/sg_gs_stub.c` | Graphics setup and alignment |
| `0x00100108..0x002D9730` | `src/game/` | Core game subsystems |
| `0x002D9730..0x002D98A8` | `src/game/platform/` | `FFXIsPC`, `FFXIsDebug`, `FFXGetLang`, `FFXSetVideoMode`, `TkIsDebug` |
| `0x002D98A8..0x002DBA00` | `src/sdk/libgraph/` | `sceGs*` graphics synthesiser library |
| `0x002DBA00..0x002DC110` | `src/sdk/libdma/` | `sceDma*` DMA library |
| `0x002DC110..0x002DDB48` | `src/game/platform/` | VU0 matrix/vector helpers (`FFXVu0*`, `FFXSamp0ViewScreenMatrix`) |
| `0x002DDB48..0x003003B0` | `src/sdk/` | `libpad`, `libmc`, `libcdvd`, `libipu`, `newlib`, `libgcc`, `libkernl` |

## `src/game/` Subsystems

Counts follow the PAL build inputs in [units.txt](../config/units.txt).
Regional additions are listed separately in [extra_units.txt](../config/extra_units.txt).

| Directory | Units | Description & Evidence |
|---|---:|---|
| `game/` | 2 | `libmscd.c` (`dvd_cd_fat_*`), `hddcopy.c` (`hdd_`/`hd_`) |
| `chr/` | 38 | Character and model system (`src/chr/chr.c`, `src/chr/cache.c`, `Ch_`/`ChN_`, `tex_anim.c`) |
| `main/` | 23 | Memory and scene graph core (`src/main/mem.c`, `src/main/mem2.c`, `Sg_`/`sg_`) |
| `tk/` | 9 | Toolkit, CD/save/thread helpers (`tklib.c`, `Tk*`) |
| `atel/` | 40 | ATEL event script virtual machine (`Atel*`, `0x00126D68..0x0014F3E0`) |
| `battle/` | 47 | Battle engine and camera (`Ms*`, `0x00153EA0..0x00157798` and `0x001A56F8..0x001EF910`) |
| `movie/` | 5 | FMV playback and audio streaming (`movie_cd.c`, `movie_str.c`) |
| `menu/` | 17 | Menu core (`0x001691C8..0x00170BC4` and `0x001EF910..0x00251178`) |
| `menu/to/` | 32 | Text, font, battle UI, and windowing (`TO*`/`_TO*`, `meswin.c`) |
| `menu/tk/` | 24 | Menu screens and control ([filename pilot](SOURCE_NAMES.md)) |
| `sa/` | 3 | Task scheduler (`sa_task.c`) |
| `yi/` | 23 | Field map and image management (`yi*`, `yiMemory.c`) |
| `rc/` | 10 | Render core and effect runner (`rcBBox.c`, `rcPacket.c`, `rcef*`, `Yn_*`) |
| `rc/bg/` | 12 | Background rendering (`rcbg*.c`) |
| `rc/dt/` | 4 | Data tables (`rcdt*.c`) |
| `rc/fx/` | 6 | Render effects (`rcfx*.c`) |
| `sqs/` | 5 | Sound sequencer (`Sqs*`, `iMusic*`, `iVoice*`, `decode.c`, `read_debug.c`) |
| `abm/` | 5 | Ability map / Sphere Grid (`abmap_*`, `eiAbm*`) |
| `particle/` | 19 | Particle system (`Ke*`, `0x00266A48..0x002931B0`) |
| `particle/eiProg/` | 9 | Particle programs (`eiProg/pppYanagi.c`, `ppp*`) |
| `op/` | 19 | Effect program opcodes (`op_*`, `opus_*`, `opp_*`, `opf_*`) |
| `op/opu/` | 6 | Effect utility opcodes (`opu_*`) |
| `snd/` | 6 | Sound driver interface (`Snd*`, `Ss*`, `TkSnd*`) |
| `platform/` | 12 | Platform settings and VU device controls |

## `src/sdk/` Libraries

| Directory | Units | Description |
|---|---:|---|
| `libgraph/` | 2 | `sceGs*`; `sceGsSetDefTexEnv` is linked apart, between newlib and libgcc |
| `libdma/` | 1 | `sceDma*` |
| `libpad/` | 1 | `scePad*` |
| `libmc/` | 1 | `sceMc*` |
| `libcdvd/` | 1 | `sceCd*` |
| `libipu/` | 1 | `sceIpu*` |
| `newlib/libm/` | 51 | Original newlib source: `fdlibm` single and double precision |
| `libgcc/` | 2 | `fp_bit.c` (`fp-bit`/`dp-bit` soft-float) and `libgcc2.c` (constructors, 64-bit integer/float helpers) |
| `newlib/libc/` | 75 | Original newlib source: stdio, stdlib, reent, ctype, locale, string, and the R5900 assembly |
| `libkernl/` | 9 | EE kernel syscall stubs, SIF/RPC, file I/O, `tty.c`, `iopreset.c` |

### newlib

[src/sdk/newlib](../src/sdk/newlib/README.md) holds the newlib source of the compiler release, unchanged, under its own
licences ([COPYING.NEWLIB](../src/sdk/newlib/COPYING.NEWLIB)). Every object of the library is one file, in the order of the original
archive. All of them, C and assembly, match with one set of flags: `-O2 -G0 -fno-builtin -DMALLOC_ALIGNMENT=16`. The last
comes from newlib's `configure.host`. `-fno-builtin` follows from the code: `atan2` and others call `fabs` instead of using `abs.d`.

These objects are linked whole, with their own `.rodata` and `.data`. `config/newlib_sections.tsv` lists where these sections go,
and `configure.py` cuts the same ranges out of the data that splat extracts (`build/cut/`). Five objects have only data:
`ctype_`, `impure`, `environ`, `s_infconst` and `s_lib_ver` have an empty address range in `config/units.txt`.

## Unit Naming Conventions

1. **ELF `__FILE__` strings**: Units containing an original `__FILE__` assertion or debug string keep their original filename stem (`chr.c`, `cache.c`, `mem.c`, `mem2.c`, `tklib.c`, `rcbgFP.c`, `meswin.c`, `pppYanagi.c`, etc.).
2. **Identified SDK objects**: Single-object SDK units use the library stem (`libgraph.c`, `libdma.c`, `libpad.c`, `libmc.c`, `libcdvd.c`, `fp_bit.c`, `vfprintf.c`, `tty.c`, `iopreset.c`).
3. **Address-based names.** Earlier layout work used the dominant symbol family or directory followed by the PAL start. The [name map](../config/source_names.tsv) records those paths and their proposed replacements. Only the 24 files in `game/menu/tk/` have moved.
4. **Compiler splits.** Related parts keep separate entries in `config/units.txt`. See [the naming notes](SOURCE_NAMES.md) for shared stems, original filename evidence and mixed units.
