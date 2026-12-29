# Source Tree Layout

The repository is organized into resident ELF translation units (`src/game/` and `src/sdk/`) and EE battle-effect overlays (`overlays/`).

- **`src/game/`**: Game subsystems shared with the HD ports (character, event VM, battle, menu, rendering, particle, audio, and platform glue).
- **`src/sdk/`**: Sony PS2 SDK libraries (`libgraph`, `libdma`, `libpad`, `libmc`, `libcdvd`, `libipu`, `libkernl`), `newlib` (`libc`, `libm`), and `libgcc`.
- **`overlays/group11/`** holds the matching effect sources and their `units.json` manifests. The [name map](OVERLAY_NAMES.md) lists each effect by container number and explains which folders also carry an effect name.
- **`overlays/families/`** groups related effects without a single primary owner. A normal effect and its variants share code in the main effect directory.
- **`overlays/shared/`** groups reusable implementations by subject, including the Ego classes and Opus commands. Each unit keeps its placements in the original reference manifest.
- **`overlays/wip/<reference>/`**: Local unverified drafts, git-ignored and excluded from progress. See the [overlay guide](../overlays/README.md).

## Which paths survive in the game?

Four directory names survive in game diagnostics. All ten releases
contain `src/chr/chr.c`, `src/chr/cache.c`, `src/main/mem.c`,
`src/main/mem2.c` and `eiProg/pppYanagi.c`. The magazine demo also
contains `src/id/map_id.c`. The intermediate `game/` directory, the
placement of `eiProg/` under `particle/` and all other directory choices
are our own.

The tree uses **55 exact source basenames** from those diagnostics.
Five more names have no separate file with the recorded name.
`src/chr/chevent.ac` survives across the `chevent_*` command files,
and the movie player uses `moviefunc.c` for `moviefunc.ac`.
`src/main/sugi.c` appears in the test at the end of `sggs.c`,
`albhed.c` in the Al Bhed loader in `mes_draw.c` and `tkdbg.c` in
the September debug font allocator in `snd_status.c`.

The [source inventory](SOURCE_NAMES.md#source-name-inventory) lists all 60 names by release.
The [module list](../config/modules.tsv) describes address regions and exceptions.
An exact unit start takes priority over the family and region. See the
[directory decisions](SOURCE_NAMES.md#directory-decisions) for the evidence.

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
| `chr/` | 34 | Character and model system (`src/chr/chr.c`, `src/chr/cache.c`, `Ch_`/`ChN_`, `tex_anim.c`) |
| `id/` | 1 | Map and event IDs (OPM `src/id/map_id.c`) |
| `main/` | 23 | Memory and scene graph core (`src/main/mem.c`, `src/main/mem2.c`, `Sg_`/`sg_`) |
| `tk/` | 11 | Message speed, vibration, CD, save and thread helpers (`tklib.c`, `Tk*`) |
| `atel/` | 41 | ATEL event script VM and table 4 screen, scene and light commands |
| `battle/` | 47 | Battle engine and camera (`Ms*`, `0x00153EA0..0x00157798` and `0x001A56F8..0x001EF910`) |
| `movie/` | 5 | FMV playback and audio streaming (`movie_cd.c`, `movie_str.c`) |
| `menu/` | 8 | Menu overlays, messages and choice windows |
| `menu/to/` | 31 | Text, font, battle UI, and windowing (`TO*`/`_TO*`, `meswin.c`) |
| `menu/tk/` | 24 | Menu screens and control ([Tk names](SOURCE_NAMES.md#menu-pilot)) |
| `sa/` | 15 | Task scheduler, Help and HDD menus, CD layout, movie decoding and LZ decompression |
| `yi/` | 23 | Field map and image management (`yi*`, `yiMemory.c`) |
| `rc/` | 10 | Render core and effect runner (`rcBBox.c`, `rcPacket.c`, `rcef*`, `Yn_*`) |
| `rc/bg/` | 12 | Background rendering (`rcbg*.c`) |
| `rc/dt/` | 4 | Data tables (`rcdt*.c`) |
| `rc/fx/` | 6 | Render effects (`rcfx*.c`) |
| `sqs/` | 3 | Sound sequencer (`Sqs*`, `iMusic*`, `iVoice*`, `decode.c`, `read_debug.c`) |
| `abm/` | 6 | Sphere Grid, character balance and summon material costs |
| `particle/` | 18 | Particle system (`Ke*`, `ppp*`) |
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

1. **ELF `__FILE__` strings**: A diagnostic can identify an original name within a build unit (`chr.c`, `cache.c`, `mem.c`, `mem2.c`, `tklib.c`, `rcbgFP.c`, `meswin.c`, `pppYanagi.c`, etc.).
2. **Identified SDK objects**: Single-object SDK units use the library stem (`libgraph.c`, `libdma.c`, `libpad.c`, `libmc.c`, `libcdvd.c`, `fp_bit.c`, `vfprintf.c`, `tty.c`, `iopreset.c`).
3. **Address-based names.** Earlier layout work used the dominant symbol family or directory followed by the PAL start. The [name map](../config/source_names.tsv) pairs all 342 former paths with the current names. The PAL start addresses remain in `config/units.txt`.
4. **Compiler splits.** Related parts keep separate entries in `config/units.txt`. See [the naming notes](SOURCE_NAMES.md) for shared stems, original filename evidence and mixed units.
