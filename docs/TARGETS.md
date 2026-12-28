# PS2 release targets

The default `make build` rebuilds the PAL executable. All ten identified discs
match their complete resident EE files. The EU demo and beta share one ELF,
leaving nine distinct programs. The builds use a common source tree and
release-specific compiler settings, code paths, layouts and initializers.

## Running a check

Follow [the build guide](BUILD.md) for the Docker image and period compilers.
Use your own uncompressed PS2 ISOs. A complete non-PAL code or ELF
check requires PAL inputs as well. Run the following from the repository root.

```sh
make targets
make extract-target TARGET=intl ISO="/path/to/Final Fantasy X International (Korea).iso"
make build TARGET=intl
make verify-target-iop TARGET=intl
make extract-target-overlays TARGET=intl ISO="/path/to/Final Fantasy X International (Korea).iso"
make verify-target-overlays TARGET=intl
make verify-targets
make verify-targets-iop
make verify-targets-overlays
make split
make verify-targets-hasm
```

The ISO reader uses the Python standard library. Extraction checks SHA-256 for
the game executable and sound driver before writing either one. Existing files
with different contents are preserved. The PAL inputs stay in `baserom/`. Each
other release uses `baserom/<target>/`. These files stay local.

* `make targets` lists the entries in [the registry](../config/targets.json).
  `present` indicates that both files exist. Verification checks their hashes again.
  `missing` means at least one file is absent. `unverified` entries reserve names
  for discs whose binaries have yet to be identified.
* `make verify-target TARGET=...` checks the mapped EE code, jump tables, callback
  tables, literals and VU1 for one release. It invalidates previous assembly
  and image outputs for that partial build.
  `make verify-targets` runs this partial check for every registered release with
  local inputs. An incomplete pair fails the check. Aliases run only once.
* `make verify-target-iop TARGET=...` checks the sound driver against its
  release layout. `make verify-targets-iop` validates every local executable
  and driver pair, then builds each distinct driver once. The verifier
  compares the complete IRX and prints its SHA-256.
* `make build TARGET=pal` runs the full PAL pipeline. The PAL splitter uses the
  local Python virtual environment when present, otherwise the Docker image.
* Each identified non-PAL build, such as `make build TARGET=jp`, runs the
  partial check, prepares the PAL assembly split if absent and verifies the
  complete ELF. The EU demo and beta use one layout and check each disc
  independently.

## Current scope

| Target | Whole EE units | Individual functions | Total global functions | Linked .text bytes | Share of .text | IOPSOUND.IRX |
|---|---:|---:|---:|---:|---:|---|
| `intl` (Korea) | 480 | 341 | 11,565 | 2,092,152 | 99.33% | Complete |
| `jp-intl` (Japan International) | 478 | 305 | 11,550 | 2,083,420 | 99.33% | Complete |
| `usa` | 467 | 705 | 11,450 | 2,071,248 | 99.28% | Complete |
| `oct26` | 465 | 764 | 11,444 | 2,069,480 | 99.28% | Complete |
| `sep28` | 465 | 772 | 11,396 | 2,091,544 | 99.29% | Complete |
| `jp` (Japan) | 450 | 1,176 | 11,321 | 2,031,212 | 99.24% | Complete |
| `opm` | 460 | 916 | 11,387 | 2,100,264 | 99.28% | Complete |
| `eudemo`, `eubeta` | 462 | 854 | 11,388 | 2,058,744 | 99.28% | Complete |

Across the eight distinct non-PAL executables, whole units account for
14,964,740 bytes. The 5,833 individually linked functions add 1,633,324 bytes,
bringing linked EE `.text` to 16,598,064 of 16,717,008 bytes (99.29%).
Each executable counts once. A function present in multiple executables counts
once per executable. The 91,501 global functions include both columns.

These releases all match the two VU1 programs, covering 1,788 instructions.
The Korean port includes the battle unit containing `MsDebugInfoRead`, where
the language and country settings apply even outside debug mode. Both International
editions share sound, TK and platform code. The US builds and demos lack the
two Asia mode accessors.

Japan International queries the disc for Asia mode. `MsGetAsiaMode` returns
−1 or 0 and `TkGetAsiaMode` converts this to 1 or 0 for scripts. Its menus
call `FFXGetLang` directly and pass the language to the save filename builder.
Korean International uses GIF DMA interrupt tags to draw queued shapes and
models. The [queue and handler](../src/game/op/op_deferred.c) save the DMA
registers and resume the chain after drawing. When an effect temporarily
changes a texture, `op_md_tex0_change` returns the old texture and palette
bases in a packed TEX0 value. The next pass uses it to undo the change.
The Korean renderer also queues model draws, supports a triangle strip
packet in `op_md_path3` and adds color, lighting and overlay filters.

The [sound verifier](../iop/README.md) matches the complete `IOPSOUND.IRX`
on all ten discs. PAL, Korea, Japan International and US retail share one driver.
The European demo and beta share another. October 26, September 28, OPM and
Japan each have a separate layout. The Japanese driver has 85,864 bytes
from 181 C units, 72 bytes of alignment and 848 bytes of SDK imports.
The verifier also rebuilds diagnostics, lookup tables, initialized data,
relocation records and ELF metadata for each of the six driver layouts.

The [save/load controller](../src/game/menu/tk/tk_23CBD0.c) matches on every
local disc. The September alpha and both European previews emit diagnostic
calls when scanning memory cards and updating save files. PAL and Korean
International also print the assertion message and wait 120 fields before the
first breakpoint in [yiAssert](../src/game/yi/yi_1787E8.c). All other known
builds go straight to that breakpoint.

Eight registry entries still lack confirmed binary identities. These are
`jp-intl-slpm`, `jp-mega`, `jp-hits`, `jp-intl-hits`, `pal-fr`, `pal-de`,
`pal-it` and `pal-es`. They stay outside all coverage figures. A known release
with missing local inputs is reported separately by `make targets`.

The three `SLUS_203.12` builds have separate executable hashes. The European
demo and beta share their executable and driver, so extraction also checks the
whole ISO for those two. The disc labelled `sep26` is byte-identical to `eubeta`.
The magazine disc uses `FFXDEMO/FFX.ELF` instead of its launcher.

Each successful partial check writes `build/targets/<target>/units.elf` and
`progress.json` with the reference hash, verified ranges and global function
addresses. Individual ranges include a `function` field alongside `unit`.
The partial ELF contains the linked ranges and cannot boot.
The linked totals include padding inside whole units and font bitmaps embedded
in `.text`. The report lists these data symbols under `text_objects` and excludes
them from function counts. Separately linked jump tables, VU1, overlays,
other data sections and IOP code stay outside the totals.

The linker also resolves diagnostic messages from `rodata_strings` and
pointer arrays from `string_tables` in the release layout. Each C string
is encoded in CP932 with a trailing zero. The verifier checks the bytes
at the addresses used by the compiled callers. September 28 links 739
strings (17,660 bytes), seven pointers to the party display formats and
eleven pointers to script error names. Japan links 76 strings (1,664 bytes)
from the movie player and SDK.

Similar instruction sequences alone never count as a match.

The first object in each EE build is `src/sdk/crt0.S` (200 bytes).
Japan, September 28, OPM and the European demo and beta use the 184-byte
`FFX_CRT_EARLY` variant, which requests a fixed heap and skips `_InitSys`.
The next 60 bytes come from `src/game/main/sg_1000C8.c`, which calls
`sceGsSetDefDBuff` and `sceGsSwapDBuff`. After alignment, the five functions
in `src/game/chr/chr_model.c` occupy 2,000 bytes, or 2,296 bytes in OPM
with its additional assertions.

The EE totals include assembly built from the startup source, twelve newlib
R5900 sources and kernel service wrappers. Korea also links a 528-byte
handwritten color filter with a portable C fallback. The `assembly_functions` list and
`checked_assembly_bytes` show this subset of `checked_text_bytes`.
The [PAL project figures](../README.md#progress) use a separate C-only measure.

## Handwritten EE assembly

The [assembly policy](ASM_POLICY.md) keeps handwritten functions in assembly.
Run `make split` on PAL, refresh the EE reports with `make verify-targets`,
then run `make verify-targets-hasm`. The latter command reassembles the
57 remaining policy functions from the local PAL split. The PAL check is
a control. For the other releases it uses [fixed layouts](../config/hasm_targets)
and rejects overlapping EE ranges, conflicting addresses and byte differences.
The three scheduler routines share branches and are assembled together.
Six Japanese routines have different instruction scheduling. OPM moves three
weight constants by `0x140` bytes. The check compares the constants as well
as the instructions that load them.

Each `build/targets/<target>/hasm.json` reports 12,400 bytes separately.
These functions depend on the PAL input and are excluded from the EE figures
above. The eight programs add 99,200 non-overlapping assembly bytes.
Alignment adds 1,680 bytes for Japan International, 1,652 for Korea,
2,588 for US retail, 2,692 for October 26, 2,532 for September 28, 3,136 for
Japan, 2,900 for OPM and 2,564 for the shared European preview executable.
The 19,744 alignment bytes and the reassembled functions bring coverage
to all 16,717,008 bytes across the eight non-PAL code sections.

### Complete code sections and resident executables

After a partial check and the PAL split, `make verify-target-hasm TARGET=usa`
(or any other identified non-PAL target) reads the linked
`.part` sections in `units.elf` and adds the reassembled functions. It inserts
zeroes for four-byte gaps up to the next eight-byte boundary, 256-byte font
alignment and 64-byte TTY alignment. The retail builds and October 26
have a 12-byte archive gap after `sqrtf`. OPM and the two European previews
link the demo launcher and leave eight bytes before libgraph.
The verifier compares the entire result with the original section before
writing `build/targets/<target>/ee.text.bin` and recording `full_text` in
`hasm.json`.

The resulting code covers 2,086,236 bytes in US retail, 2,084,572 in
October 26, 2,097,500 in Japan International and 2,106,204 in Korea.
OPM matches all 2,115,564 bytes of code and alignment. The EU demo and beta
each match all 2,073,708 bytes. Japan matches 2,046,748 bytes and
September 28 matches 2,106,476 bytes.

[The image builder](../tools/target_image.py) uses the linked initializers,
callback tables and jump tables and assembles both VU1 programs from source.
[Release layouts](../config/ee_data) map shared parts of PAL `.data`,
`.rodata` and `.lit4` from the hash-checked PAL input. These include opaque
game assets. The International builds relocate 388 function pointers and
264 data pointers outside the linked tables. The builder applies build dates, regional
settings and the Korean save identifier, extra draw handler and strip packet.
Function pointers must resolve to linked or reassembled code.

All [nine regional links](REGIONAL_DATA.md) use the address maps to place
individual relocation-free `.data.*` sections from a separate compilation
of their C owners. The European demo and beta share one placement recipe.
Each range in `progress.json` records its `input_section`. The packer
requires the corresponding linked part and excludes it from PAL copies.
The [per-release estimates](REGIONAL_RELOCATIONS.md) describe what would
be needed to extend this pass to objects containing pointers.

The [US initializers](../tools/ee_us_data.py) regenerate both directions of
the name conversion table, the 20-byte HDD title and the disc diagnostics.
Two PAL slots for script commands 0x259 and 0x25a are empty. Command 0x1eb
uses the linked common vibration handler. This gives each US build 387
function pointers and 264 data pointers outside the linked tables. October 26
loads its battle settings from the host, preloads an extra menu and loads
the sound modules before the memory card drivers. The preview has distinct
HDD and PFS options, Sphere Grid start nodes and damage diagnostics.

The [EU demo and beta layout](../config/ee_data/eudemo.json) builds an
identical 4,599,232-byte executable for each disc. It relocates 386 function
pointers and 237 data pointers outside the linked tables. The demo omits
two script slots, a menu option and three menu row lists. The verifier
rejects omitted pointer fields if their storage is still mapped or if the
PAL catalog does not contain them.

The [demo initializers](../tools/ee_demo_data.py) generate the 16 fixed
Sphere Grid label backgrounds and their pointer tables. The
[particle converter](../tools/ee_demo_ppp.py) takes five of the six PAL
effects, updates resource offsets and rebuilds the group and animation
tables. The [read-only data](../tools/ee_demo_rodata.py) includes the
shop diagnostics and the path back to the disc launcher.

The [OPM layout](../config/ee_data/opm.json) rebuilds the 4,648,256-byte
magazine demo. It shares the demo initializers and relocates 386 function
pointers and 237 data pointers outside the linked tables. Its own
[read-only data](../tools/ee_opm_rodata.py) includes character diagnostics,
motion and sequence dumps and the viewer path. The [floating-point
constants](../tools/ee_opm_lit4.py) include the angle limits used by the
character checks.

The [September 28 layout](../config/ee_data/sep28.json) reproduces the
4,659,392-byte alpha executable. It shares the demo particle and tag
generators and adds [diagnostic strings](../tools/ee_sep28_rodata.py).
The script error names and party display tables come from the linker.

The [Japanese layout](../config/ee_data/jp.json) reproduces the 4,534,168-byte
retail executable. It uses [four particle effects and eight Sphere Grid
backgrounds](../tools/ee_jp_ppp.py), one set of starting nodes and
[two localized menu banks](../tools/ee_jp_shapes.py) with 195 shapes.
The [Japanese initializers](../tools/ee_jp_data.py) supply the memory card
names, item order, disc index paths and early SDK defaults.

[The ELF writer](../tools/ee_elf.py) reproduces program and section headers,
alignment, BSS sizes, small data, register information and DVP metadata.
PAL uses the regular linked ROM for its resident sections. Each complete
build compares the stripped file byte for byte with the local executable
and checks its registered SHA-256 before writing `ee.elf` and `image.json`
in `build/targets/<target>/`. This check covers the main ELF only. Disc
archives, sound drivers and battle-effect overlays have separate checks.

For a new layout, `make port-target-hasm TARGET=jp` writes
`hasm-proposed.json` and `hasm-preview.json` under `build/targets/jp/`.
Review the addresses before using `APPLY=1`. Normal verification uses only
the saved placements and symbols.

## Battle-effect overlays

All 710,130 detected function instances match across nine distinct sets of
effects. They account for 122,655,516 bytes, including 105,312,836 bytes
from the 610,582 instances outside PAL.
The two European previews have identical group contents and count once.
A complete effect here has matches for every function detected by the
[overlay analysis](../tools/overlay_map.py). The detection uses entry points,
calls and instruction patterns. These figures exclude resources, padding
outside function ranges and code the analysis may have missed.

| Target | Complete effects | Matched functions | Verified function bytes | Share |
|---|---:|---:|---:|---:|
| `pal` | 584 / 584 | 99,548 / 99,548 | 17,342,680 / 17,342,680 | 100.00% |
| `intl` | 584 / 584 | 99,547 / 99,547 | 17,342,512 / 17,342,512 | 100.00% |
| `jp-intl` | 581 / 581 | 99,188 / 99,188 | 17,273,940 / 17,273,940 | 100.00% |
| `usa` | 579 / 579 | 99,055 / 99,055 | 17,189,632 / 17,189,632 | 100.00% |
| `oct26` | 574 / 574 | 98,796 / 98,796 | 17,049,516 / 17,049,516 | 100.00% |
| `sep28` | 569 / 569 | 98,443 / 98,443 | 16,893,368 / 16,893,368 | 100.00% |
| `jp` | 563 / 563 | 95,765 / 95,765 | 16,553,660 / 16,553,660 | 100.00% |
| `opm` | 45 / 45 | 9,734 / 9,734 | 1,490,252 / 1,490,252 | 100.00% |
| `eudemo`, `eubeta` | 47 / 47 | 10,054 / 10,054 | 1,519,956 / 1,519,956 | 100.00% |

`make extract-target-overlays` checks the executable and driver, then reads
group `0x11` into a local `group11.zip` beside them. The demo archive has its
own sector origin. Each [release layout](../config/overlay_targets/) pins
the first file index and SHA-256 of the decoded group. The hash includes
each relative effect number and length as little-endian 32-bit words,
followed by the effect bytes in ascending order.

`make verify-targets-overlays` checks every available bundle, listing missing
bundles and unidentified releases separately. It compiles each selected
[overlay source](../overlays/) and flag combination once. The linker resolves
MIPS relocations from the saved addresses and checks the emitted instructions
and literals against the disc. Overlapping matches count once. The report
in `build/targets/<target>/overlays.json` includes the merged ranges per effect.
Normal verification checks the digest of those ranges and all saved totals.

For discovery, first run `make verify-target TARGET=jp` to refresh the EE
symbol addresses, then `make port-target-overlays TARGET=jp`. Review
`overlays-proposed.json` and `overlays-preview.json` under `build/targets/jp/`.
Repeat with `APPLY=1` to update the primary layout. Each effect uses inclusive
runs of indices ordered by PAL text offset and source path. Local moves use
byte offsets from the overlay base. A new string without a PAL address is
keyed by its source unit's text offset. Most effects share the resident
addresses of their release. A direct reference or two surrounding addresses
with the same displacement can identify a short callback. An adjacent
verified callback can also anchor a matching pair of identical stubs.

Japanese effects 60 and 777 contain references to earlier EE builds.
Each has its own resident symbol map. Effect 777 is a debug variant of
effect zero. [Effect 60](../overlays/group11/jp_060/sources.json) combines
shared scene routines with earlier character and particle structures.
The particle slot starts at node offset `0x40` and its pose at `0x90`.
The original Japanese Scan and Death effects also retain diagnostic
calls with vector names. The verifier checks the string literals as well
as the instructions that reference them.

The original Japanese release includes an extra diagnostic in the arc solver
and uses the earlier shard routines. Some effects on the same disc use a
different character library. The September preview similarly mixes two pool
implementations. October 26 has the earlier sprite command. The two
International releases differ in formation language selection and compiler
settings for effect 662. Early versions of the reels pass only the symbols to
the battle system. The Japanese builds of some effects also reset cloth state
differently and control VU0 interrupts around matrix multiplication.

The early Delta Attack scripts place the targets directly in a circle.
They apply damage during the sparks instead of scheduling repeated hits
during the burst. The short alternate effect uses a compiler workaround
in the discarded long opening to reproduce the spill slots for the beam
triangle. The US retail and October 26 Extract effects use the target's
motion signal and a second sound cue slot.

The verifier can link named functions from a partially shared unit and
can reuse units from related effects. The saved layout specifies the
source effect and its local moves. Each imported function still has to
match at its destination after relocation.

## Battle layouts

The field offsets in [types_battle.h](../include/ffx/types_battle.h) refer to PAL.
The two International releases use that layout. The other targets select one
of two variants in their layout JSON.

* `FFX_BTL_US` covers `usa` and `oct26`. The script name holds 20 bytes and
  the converted name holds 40. Character flags start at `BtlChr + 0x23c`.
* `FFX_BTL_EARLY` covers `jp`, `sep28`, `opm` and the European demo and beta.
  Only the 20-byte script name remains. Character flags start at `0x214`.
  The original `jp` also lacks the motion request flag and accumulated bribe
  amount. Its bribe check compares the current payment with 20 times max HP.

Both variants use 8-byte battle messages and store stat 337 in the character
parameters. Damage slots, message queues and other fields move by different
amounts.

`MsSetSaveData` reads equipment, HP, MP and Overdrive through
`BattleChrParams`. In `MsChrSeGet`, the death flag and the sound table move
independently. The US builds shift the flag by 8 bytes and the table by
16 bytes. The earlier releases shift them by 84 and 92 bytes respectively.
The function uses the shared `BtlChr` layout for both accesses.

The [camera module](../src/game/battle/ms_1A56F8.c) matches as a whole unit
on all ten releases with local inputs. PAL and both International editions
support a ninth shake mode. It increases each shake record from 12 to 36 bytes.
Each camera has two tracks with three shake records each. After alignment,
the extra fields increase the track size from `0x5e0` to `0x620` and the
camera size from `0xd20` to `0xda0`. Each screen has two shake records and
grows from `0x190` to `0x1c0`. The US retail build shares the smaller records
with the previews but also has the separate `MsScreenFocusReset` function.

## Sound commands and diagnostic calls

The Japanese release uses a different set of EE packet IDs in
[the sound command queue](../src/game/sqs/sqs_251178.c). The memory sort
switch has ID 4 instead of 5. The group starting at `SqsSoundMuteSet` starts
at 7 instead of 9. Two packet formats also use these IDs for dispatch.
This covers the linked EE functions only. The IOP driver has its own check.

[Source line shifts](../include/ffx/source_lines.h) apply to the original
line numbers passed to error reporting, allocation and memory checks.
Even within one source file, different regions can have different shifts.
The early disc builds omit HDD trace calls and allocate 256 MiB partitions
using the Japanese product identifier. October 26 and US retail record
installation stages and results in two globals. They share the early
20-byte icon patch but use 128 MiB partitions like PAL and International.
PAL and International retain the original line numbers and traces.

September 28, OPM and the two European previews use the full control byte
for both intra and predicted movie frames. Later decoders split this byte into quantiser
scale type and intra DC precision. The previews still query the debug flag
after a sound command. October 26 and US retail also display three signed
error counters when that flag is set.

These four builds include a [demo disc launcher](../src/game/tk/demo_disc.c)
between libm and libgraph. It parses eight numeric arguments and keeps the
argument vector for the return to `SCE_DD.ELF`. Only this object uses
`-G8`. The port checks the signed GP-relative loads and stores against the
release's register information, then GNU ld resolves the two external variables.

In Japan the [movie player](../src/game/movie/movie_str.c) starts the
play loop directly. It switches stacks for decoding and display calls,
including the message shown while the drive retries a read. Each PCM
buffer holds 0x6400 bytes. Later releases use 0x7800 bytes and start
the loop through a task wrapper. The Japanese [file service](../src/sdk/libkernl/libkernl_2FBBE8.c)
also omits the slot field in read and write requests.

The Japanese [controller library](../src/sdk/libpad/libpad.c) expects
Padman 3. It uses 96-byte port slots with an inline DMA buffer and sends
the motor command and button mask query through RPC. The later library
expects Padman 4 and reads the mask from the latest input frame.

The Japanese [disc library](../src/sdk/libcdvd/libcdvd.c) uses a separate
buffer for seek requests. Its search result occupies 32 bytes. Later builds
append a four-byte flag. The earlier library binds the power-off service
through RPC and disables interrupts inline when changing the callback.

The Japanese [model splitter](../src/game/yi/yi_180B70.c) includes both
`yiOmd_SplitByBounds` and `yiOmd_ExtractInBounds`. Its complete 15,696-byte
code section and jump table match after linking. Several Japanese rendering
and effects units use the original EE assembler to preserve branch delay slots.

The resident Japanese OP library omits several diagnostic calls that remain
in the Japanese effects. The Korean model renderer schedules a delay
differently in the twelve packet loops for `op_md_prim_ot` and
`op_md_prim_ot_fog`.

## OPM character diagnostics

The magazine demo records the caller of character accessors and checks the
character handle and model count. The [script handlers](../include/ffx/chr_event_assert.h)
also report unbound characters. These checks use the source file and line
numbers embedded in the demo.

The [character update code](../src/game/chr/ch_1074A8.c) checks matrix
alignment and the model version used for mouth animation. When motion event
logging is enabled, it prints the event type, frame range and value. The
entire compilation unit matches, including the floating-point constants.
The [motion group dump](../src/game/chr/ch_104718.c) distinguishes event
and resident groups. During [startup](../src/game/main/sg_11A538.c),
the PC flag selects a sound project path before cache initialization.
The [host file reader](../src/game/main/sg_11EE40.c) logs file names,
offsets and lengths in this build.

## Timing and particle simulation

PAL and Korean International use the video mode to choose a 50- or 60-frame
second. The other targets select `FFX_ATEL_FIXED_60`. Their play timer
advances after 60 frames. They also select `FFX_RCFX_EARLY`. The simulation
takes its end time from the caller and processes the full list of springs.
The later implementation advances by half a time unit and caps the loops
at 32 time steps and 256 springs.

The battle menu limit timer uses 30 frames per second on the releases
before International. Their effect scripts also use an earlier command set.
The October preview and earlier versions pass integer HSV values to the
renderer. US retail scales them by 1/4096 and supports the weapon tint and
stone condition commands. Its palette bias uses 1/256, compared with 1/16
in the International and PAL versions.

## Controller input

The original Japanese build keeps a single set of repeat counters and a
28-byte sample. Later builds also derive direction buttons from the stick,
keep a second repeat mask and use 32-byte samples. The four-sample ring and
counters change the size of `TkControler` from 168 to 192 bytes. The Japanese
ATEL input path reads only the first mask.

## ATEL and message windows

The original Japanese release selects two strings from a single message
table. Its [ATEL controller](../include/ffx/types_atel.h) is 556 bytes long,
with the script pointer at `0x3c`. Other releases support a second table and
use a 568-byte controller with the script pointer at `0x48`.

The earlier scene accessors return the loaded sequence pointers.
Their draw wrapper calls `TkMenuExecLayer` directly. In October 26 both ATEL
and menu code poll the same nonblocking language swap. State 21 immediately
starts the battle data step in state 22. US retail has a separate blocking
entry point and returns to the caller between these two states.

The script and menu window formats changed independently. In `jp`, `opm`
and the European demo and beta, `FFX_ATEL_SHORT_WINDOW` selects 40-byte
script windows. The remaining releases have a four-byte field for extra
message type flags. In particular, `sep28` already has that field but still
uses the early [menu window](../include/ffx/types_platform.h).

* `FFX_MSG_EARLY` selects the 228-byte menu window for `jp`, `sep28`, `opm`
  and the European demo and beta. The hiragana setting selects the text
  and macro column when opening a message.
* `FFX_MSG_US` selects the 260-byte window for `usa` and `oct26`. It keeps
  the current page for both languages so the menu can switch between them.
* PAL and both International releases use 272-byte windows. They also keep
  the start of the selected message and support automatic page changes.

The early releases use a 16-byte [glyph record](../include/ffx/menu_caption.h).
The palette, width, height, vertical offset and marks each take one byte.
Later releases use a 32-byte record with wider fields. The original Japanese
release and OPM store the current glyph at scratchpad address `0x70000000`
and the text item at `0x70000100`.

The early message loader allocates the Al Bhed table from the size of
message file 5 and reads it from disc. Script text and menu macros both
use dictionary zero. The Japanese script command for message options
queries the hiragana setting directly. The European previews and OPM
also check the saved language when choosing English text.

## Sphere Grid

The [grid work area](../include/ffx/types_abm.h) ends at `0x01e80000`.
Its size, rounded up to 16 bytes, determines the addresses of the grid,
menu state and link samples. The menu state takes `0x2708` bytes and the
sample buffer takes `0x18000` bytes.

* PAL and the International releases use five links per node and 130 icons.
* `FFX_ABM_FOUR_LINKS` removes one pointer from each of the 1,024 nodes in
  the US releases, the original Japanese release and the demos.
* `jp`, `sep28`, `opm` and the European demo and beta also use
  `FFX_ABM_123_ICONS` and `FFX_ABM_FIXED_TAGS`. With seven fewer icons,
  the marker array starts another 336 bytes earlier in the work area.

All markers occupy 80 bytes. A fixed tag uses a pointer to a background
shape in place of the 12 bytes reserved for label measurements. The radius
moves from `0x3c` to `0x34`, the node index from `0x44` to `0x3c` and the
placement byte from `0x4e` to `0x46`. Changing the active character refreshes
the seven tag shapes. The early ring and label drawing routine groups the
first two rows of its VU0 matrix product in one assembly block. All five
early builds match after linking.

PAL and Korean International choose window widths by language.
The other builds use fixed widths for the move and help windows.
The earliest command menus scan 286 entries. Later versions query the
entry count at runtime. Japan starts with one grid layout. The US builds
select a layout from the save options and skip the later initial clear.

[The layout test](../tests/test_battle_layouts.py) checks battle, camera, controller,
ATEL, menu and grid offsets with the EE compiler. Run it inside the build image with
`python3 -m unittest discover -s tests -p test_battle_layouts.py`.

## Transferring compilation units and functions

Run discovery after adding a release or adapting a unit. For a new layout,
`port-target` starts with whole units. Use `port-functions` to include individual
functions from the remaining C files. Once a layout has individual functions,
both commands check them during discovery.

```sh
make port-functions TARGET=jp
make port-functions TARGET=jp APPLY=1
make verify-target TARGET=jp
```

* The preview writes `build/targets/<target>/proposed.json`. Both modes write
  `port.json` in the same directory with changes from that run, reasons for
  skipping units and functions, relocation counts and the number of external
  symbols. A skipped unit may still contain verified individual functions.
* Apply updates [config/targets](../config/targets) after a successful link and
  byte comparison. Normal builds use the stored layout directly. They never
  discover replacement addresses while checking a source change.
* Run discovery on `eudemo` for the shared European demo and beta layout.
  Run verification on each disc. PAL remains the full reference build.

The scanner compiles the C and newlib assembly sources listed in `config/units.txt`
and any release-specific objects in `config/extra_units.txt` with the release
defines and unit flags. In a partial EE build, `INCLUDE_HASM`
marks the object with `.ffx_omitted` wherever a PAL assembly body is unavailable.
Only sized C functions can be selected from these objects. The kernel wrapper
unit supplies its own [service definitions](../src/sdk/libkernl/ee_syscalls.h)
and can also match as a whole. These builds do not need a PAL assembly split.

An optional release prefix on a [compiler flag](../config/cflags.txt)
limits it to that release. The original Japanese save controller needs
`jp:game/menu/tk/tk_23CBD0 -Wa,-al=/dev/null` to keep ee-as from adding four
extra instructions. The five early menu builds use the corrected delay-slot
assembler for `to_21FDD8` so the final store of the menu IDs can share the
call to `AtelGetHyoukaMenuEnable`.

The scanner searches for a fixed run of instructions, then checks
every bit outside the object's ELF relocation fields. For each possible placement
it recovers jump targets, signed HI16/LO16 pairs and GP-relative literal addresses
from the original and linked addends. It checks relocated 32-bit table entries
against the release's read-only data. Only a single matching placement qualifies.

In `Sg_MFIFOInitState`, two stores use fixed registers with signed 16-bit
displacements. The compiler takes their split address constants from
`g_SgMfifoSide` and `g_SgMfifoFullWaits` in the release symbol map.
Relocations in other functions establish both addresses. For a new release,
rerun discovery after these two symbols appear in its layout.

Whole units can also place initialized `.data` at a relocated address. For
example, newlib's malloc bins reference the same array they belong to. Each
pointer is relocated before the comparison. An unreferenced initializer needs
at least 16 bytes, no relocations and a unique aligned match. The linker then
rebuilds the full section at the recorded `data` address. These bytes count
towards `checked_data_bytes`, separately from callback tables.

When a branch has a `lui` in its delay slot and the same `lui` immediately
before its destination, both paths can share one low relocation. The scanner
checks the target, register, instruction and symbol before reusing the
fall-through pair. This occurs in `MsDeleteInputCue` on September 28.

For a high relocation whose low half was paired outside the function,
the scanner also checks the register's local uses. It accepts a single
matching low relocation before the next load of that register. Only unrelated
`addiu` or `lui` instructions, `sd` to the stack and a `jal` immediately before
the low relocation in its delay slot may intervene. The last case excludes
the return address register. Ambiguous uses remain unresolved.

For unmatched units, the scanner uses sized global ELF function symbols as
boundaries. It rebases local jumps and switch tables relative to the function,
and converts jumps to other known function starts into symbol references.
For callback addresses, the scanner pairs `lui` and `addiu` by register
in instruction order. It converts a section offset into a symbol reference
only when the high addends agree and the signed low half leads to a unique
sized function entry. Multiple branches can supply the same high half.
Repeated loads can also reuse one high half when they select the same
callback and preserve the source register. The linker resolves the new
relocations at the target address.

Functions of at least 64 bytes can qualify through a unique match. A known
symbol address lets the scanner check shorter functions too. After exhausting
references, the scanner looks between verified functions in the same object.
Both neighbours must have moved by the same amount. Every intervening function
and any alignment padding must match at the implied addresses. A conflict
rejects the whole run. The scanner repeats these steps as it finds new callees.

For one short function at an object or handwritten assembly boundary, the
scanner checks both immediate neighbours in the PAL catalogue. Both must
have the same displacement from PAL, the compiler must emit the catalogued
size, and any gap on either side must contain at most 12 zero bytes. Assembly
placements provide addresses only. The function still has to pass relocation
checks, linking and byte comparison.

When a changed function breaks a run, the scanner can still test individual
short functions. It projects the offset from each nearest verified neighbour
in the same object and respects the order of the surrounding symbols.

* With all relocation targets known, the complete resolved body must occur
  exactly once in the executable's code. Between two verified neighbours the
  scanner can also try independently referenced addresses. A body shorter
  than 24 bytes needs a known relocation for this step.
* To infer a new relocation target, the function must be at least 24 bytes
  long and unique even after masking relocations. An incoming reference
  must agree with the projected address.
* An incoming reference can be a direct MIPS `jal` or a pointer in `.data`
  flanked by two verified function addresses. These checks guide discovery.
  The normal conflict checks, final link and byte comparison still apply.

Functions can share a compiler-emitted `.rodata` or `.lit4` block within one
source unit. Each reference must resolve to the same base address and the
complete block must match. The linker emits the block once, applying the
target global pointer to GP-relative loads. Pools with their own relocations,
shared writable data in fragments, unresolved relocation pairs and cross-function switch tables
still require manual work.

Each entry in `functions` records the source unit, start, size and any
`jump_tables`, `rodata` or `lit4` addresses. The verifier emits separate
sections from the freshly compiled object bytes and their relocations. It links these alongside the whole units,
checks the linked function addresses and compares every range with the disc.
When an entire unit matches later, it replaces its individual entries only if
their addresses agree.

Existing mappings take priority. Linked definitions replace external addresses
when the two agree. Conflicts, overlapping ranges and ambiguous matches stay
out of the layout. Very short units, assembly dependencies and unsupported
data layouts need separate review. A compiler error or a failed final comparison
stops the update. A successful comparison establishes byte equality in the
checked ranges. Review the meaning of newly inferred external names separately,
especially for calls to functions outside those ranges.

## Callback tables

The [PAL catalog](../config/pal_callbacks.json) records 263 runs of function
names in `.data`. Regenerate it with `python3 -B -m tools.port_callbacks` from
the repository root after changing PAL names. Only regeneration requires the
hash-checked PAL executable. Each run has at least three pointers to at least
two distinct functions. Up to three internal null slots preserve the spacing
of optional callbacks in records such as `AtelOperation`. Run boundaries
describe the pointer sequence and may differ from C array boundaries.

After exhausting the other function matches, the scanner aligns two distinct
compiled callbacks at the same spacing in the target. Intervening nulls and
known addresses must agree. Each unknown name must point to a single aligned
address in target code, with no competing name for that address. The address
lets the scanner test even an eight-byte function. Its compiled instructions
and relocations still have to pass the normal checks.

Each `callback_tables` entry maps a target address to the starting address
of a PAL run, a zero-based `first` slot and a slot `count`. Only fully resolved
ranges qualify. A range can cover part of a run. The verifier emits a symbolic
`R_MIPS_32` relocation per pointer and a zero word per null. It checks every
callback against linked code definitions and compares the resulting bytes
with the target's own `.data`. Rediscovery must preserve previously verified
slots. External symbols alone cannot satisfy this check.

Across the eight distinct executables, 2,113 ranges cover 24,070 pointers
and their internal nulls. Of these ranges, 1,990 span a full PAL run.
The 243,288 verified data bytes appear separately as `checked_callback_bytes`
in `progress.json` and do not contribute to the code percentage.

## Comparing unmatched functions

Run a comparison after a port to identify differences worth investigating.
The first command checks one release. The second runs the same comparison
for every available non-PAL disc and groups changes across releases.

```sh
make diff-functions TARGET=usa
make diff-targets
```

The scanner compiles the remaining eligible C files using the release's flags.
It writes `build/targets/<target>/differences.json`. These reports have no
effect on layouts or verified coverage. Each function has a source unit,
candidate start, compiler size and category. Fixed-position comparisons
also have word counts and up to 64 changes.
Offsets are relative to the function start. Values go from the compiled
object to the release ELF. The raw compiled words still contain REL addends.

* `symbol` means the address came from the layout. `sequences` means at
  least two distinct, non-overlapping 16-byte instruction sequences each
  occurred once in the target. They must imply the same start or agree
  with the block alignment below. The scanner avoids known ranges and
  rejects competing inferred ranges. `unassessed` counts
  functions for which it could not establish a suitable comparison window.
* `constant`, `offset`, `address` and `conditional` describe local edits,
  including immediate operands, memory displacements, stack or GP accesses,
  branches and comparison limits. `repeated_offsets` groups shifts observed
  in at least two functions in one source file. A base register can also hold
  a global address. Confirm the struct and field against the C source.
* `block` reports insertions, deletions and replacements that change the
  length of a region. `structural` covers the remaining large or unclassified
  differences at fixed offsets. `masked_equal` means only relocation fields
  could differ.
  Check `reference_issue` for conflicting symbol addresses or unsupported
  relocation and data layouts. Missing references can still be unresolved.
* `build/targets/differences.json` groups matching sets of instruction edits
  by unit, function and compiler size. The `shared` list excludes block,
  truncated, structural and masked-only comparisons and reference issues. Releases with
  identical ELF hashes share one entry.

### Changes in block length

The [block scanner](../tools/target_blocks.py) aligns MIPS instructions in a
window bounded by the next known code start and the end of `.text`. It
considers compiled functions from 48 bytes through 16 KiB. A target window
can grow by up to half the compiled size, capped at 512 extra bytes.
For each candidate run the scanner checks fixed instruction bits with the
source object's relocation masks. It allows branch displacements to move.
The destination of a call or branch still needs review.

Each reported gap lies between runs of at least four instructions with
unique context in both windows. The first run must begin at equal offsets
within the first six instructions or immediately after them. The last must
reach the end of the compiled function. Runs must cover at least 60% of the
longer body. Repeated tails, changes at the very end and heavily reordered
code can therefore remain unclassified.

A `block` row records the estimated `target_bytes`, the number of
`aligned_words` and a list of `blocks`. Each block gives the offset and
length in bytes on both sides, from compiled source to target. A zero
compiled length indicates an insertion. A zero target length indicates a
deletion. The cross-release `shared_blocks` list groups matching positions
and lengths across distinct executables. The contents may differ.

For example, the US build of `AtelResetForGameOver` skips three calls after
`AtelResetScreenFilters`, removing 24 bytes. Its movie frame handler adds a
call to `print_sound_debug_info` and a delay slot, adding eight bytes. These
variants now pass the normal link and byte checks.

### Operand changes

The per-release `operand_shifts` list groups changes at two or more sites
within one source unit by operand kind and signed difference. Each site
includes the function name, instruction offset and both values. This can
reveal a sequence of command IDs or several shifted fields in a single
function. The scanner separates constant loads, comparisons, memory
displacements and immediate additions. It skips stack, frame and GP offsets.
For known diagnostic calls it checks the argument register and nearby
instructions, including the delay slot. A likely source line has a
`line_call` annotation and belongs to the `source_line` group.

The cross-release `operand_variants` list compares the same compiled word at
the same position in a function of the same size across distinct executables.
It shows the target values even when other instructions in the function
differ between releases. Both lists exclude truncated comparisons, structural
changes and known reference conflicts. These groups guide source review.
Only recompilation, linking and byte comparison can increase coverage.

For example, the [Sphere Grid](#sphere-grid) has both array size changes
and field offset changes within fixed-size records. Recompile and run
`port-functions` to validate such changes against the complete linked ranges.

## Extending a port

1. For a reserved release, run `make extract-target` with its ISO. The tool
   prints the hashes and stops before writing files. Confirm the disc identity,
   add the hashes and any nonstandard paths to the registry, then extract again.
2. Use `make port-target` to generate the initial layout. For manual edits, each unit key names a
   source under `src/` without the `.c` or `.S` suffix. Record its target start address,
   exact text size and jump table addresses in compiler emission order.
   Record any compiler-owned literal addresses in `rodata` and `lit4`.
   Supply addresses for unresolved external symbols.
3. Keep differences in the shared sources. The build defines `FFX_TARGET_<KEY>`
   with uppercase letters and underscores, plus any feature defines in the layout.
4. Run `make verify-targets` and the full PAL build after changing shared code.
   The test suite also checks the registry without requiring a disc.

```sh
python3 -B -m unittest discover -s tests -p test_targets.py
python3 -B -m unittest discover -s tests -p test_port_units.py
python3 -B -m unittest discover -s tests -p test_target_diff.py
```
