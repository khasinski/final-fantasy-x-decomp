# Source readability

## Pilot

Starting at `4d2e90eb7d`, nine resident files were edited by hand. The ten
source counters below fell from **185 to 25**. Six files reached zero on
these measures. The 25 remaining occurrences comprise ten register pins
and nine empty barriers in two Korean-only files, one goto, four occurrences
of unknown globals and one unidentified stub.

## Selection and measurement

I used [the source report counters](REPORTING.md) in
[`tools/status_quality.py`](../tools/status_quality.py). For the selection
I ranked 270 files under `src/game` with fewer than 650 nonblank lines after
removing comments and preprocessor directives. The score was the sum of
the ten counts divided by the line count plus 60. The extra 60 reduces
the advantage of very short files. The first five cover VU0, particles,
the ordering table, capture and map DMA. I added two larger high-density
files and two targeted cases to cover literal pointers and control flow.
This selection deliberately favors concentrated problems.

Counts are lexical occurrences, including repeats and alternate release
branches. For example, five input bytes used in three capture paths count
as 15. The scanner omits nested dereferences and offsets expressed with
identifiers. It recognizes eight hex digits in address names, so the
seven-digit `func_202CF08` and the overlay-specific names need a separate
inventory. Constants, casts and words such as `arg0` have no score.
A zero means only that these ten patterns are absent.

Each cell gives before → after. A dash means zero in both versions.
Offsets are direct dereferences at literal displacements. Pointers exclude
nulls and hardware registers as classified by the project. Pins and barriers
count the actual source constructs. Times are approximate minutes of work
on each file, including local compiler experiments. Long builds overlap
other work and are accounted for separately.

| File under src/game | Rank | Lines | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Min |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| platform/devvu0.c | 1 | 130 → 139 | 44 → 0 | – | – | – | – | – | – | – | – | – | 4 |
| particle/pppKey.c | 2 | 188 → 115 | 36 → 0 | – | – | – | – | – | – | – | – | – | 1 |
| op/op_deferred.c | 3 | 187 → 198 | – | – | – | 4 → 4 | – | – | – | – | 14 → 9 | 9 → 8 | 2.5 |
| main/sg_capture.c | 4 | 97 → 98 | – | – | – | 15 → 0 | – | – | – | – | – | – | 1.5 |
| yi/yiTexDma.c | 5 | 41 → 54 | – | – | – | – | 8 → 0 | – | – | – | – | – | 1.25 |
| battle/ms_reward.c | 10 | 426 → 464 | – | – | – | – | 7 → 0 | 25 → 0 | – | – | – | – | 2.75 |
| rc/dt/rcdtTm2.c | 13 | 283 → 292 | – | – | 1 → 1 | – | 10 → 0 | 6 → 0 | – | – | – | – | 1.25 |
| op/op_filter_overlay.c | 22 | 48 → 50 | – | – | – | – | – | – | – | 1 → 1 | 1 → 1 | 1 → 1 | 2 |
| menu/to/to_world_map.c | 35 | 169 → 186 | – | 3 → 0 | – | – | – | – | – | – | – | – | 1 |
| Total | | 1,569 → 1,596 | 80 → 0 | 3 → 0 | 1 → 1 | 19 → 4 | 25 → 0 | 31 → 0 | – | 1 → 1 | 15 → 10 | 10 → 9 | 17.25 |

Three companion files carry only the shared changes. The register type
moved out of `platform/devvu0_busy.c`, the menu work constants moved out
of `menu/to/to_menu_data.c`, and `main/util.c` uses the renamed host entry.
None changes the ten counts. The new shared declarations and the regional
symbol tables keep their original layouts and addresses.

## Evidence and retained constraints

* **VU0 device.** The densest file transfers 16 integer and six control
  registers in each direction. The type already present in the busy check
  matches the 32 quadword vector slots, six words and 16 halfwords.
  The control instruction encodes the register number directly. Passing the
  unused busy-check argument in `PutCnd` swaps the save of s0 and the move to
  s1 at text offsets 0x168 and 0x16c. Direct field operands also alternate
  v0 and v1. The transfer variable and EE call form preserve both sequences.
* **Particle keys.** One frame check and two slot accesses cover four
  callback families. `ScriptWork.frameTime`, `T6_PrEnt.slot` and the existing
  `SLOT_WORK` accessor agree with neighboring particle programs. The payload
  starts at 16 for 32-bit lanes and 8 for halfwords. The unused bytes keep
  offset names. The B and second float families still have separate entries.
  A host exercise called all 24 callbacks with the two slots in reverse
  memory order. It checked pause, key and non-key frames, rate accumulation,
  resets and the width of the halfword stores.
* **Deferred GIF drawing.** This is the highest concentration of pins and
  empty asm. Only Korean International links this file. The two words
  `D_003F3824` and `D_003F3828` are cleared on entry here and in `op_ot.c`.
  No read establishes a purpose. The five removed pins covered the first
  control and tag-address reads, the DMA command, MADR and the restored
  control word. One redundant entry barrier also disappeared. Without the
  two remaining mask barriers the QWC store crosses either the mask load
  or the AND at 0xcc–0xd4. Removing the head use advances the next address
  load above the channel start. The bucket and entry constraints distinguish
  a2 and t2 even when both hold the same address. Dropping the queue pin
  changes the base load at 0x24c from v1 to v0. In the interrupt handler,
  unpinning the channel exchanges s1 and s2. The remaining count moves
  from a1 to v0 if unpinned. The volatile view preserves the descending
  TADR, MADR and control loads. The unlink barrier keeps those loads after
  the queue updates.
* **Debug capture.** The repeated five-byte timestamp was a test of naming
  absolute inputs. Only the filename argument order is known. The fields
  are numbered in that order. The executable calls the same external
  routine with formatted mkdir and chmod commands in two source files.
  `Sg_HostShell` describes that interface. Its implementation is outside
  the main ELF. The delay and snapshot are now shared.
* **Map DMA.** Eight references to one temporary in 41 lines obscured the
  GIF channel. The control bits follow `DmaControl`. The loader in
  `yiRender.c` puts a VIF command in front of the GIF data. Skipping one
  quadword in `textureHead` gives 0x27640 and leaves 0x4007 quadwords.
  The flush sends two quadwords, excluding the packet's stack padding.
  A single range check replaces the two original comparisons at 0x104
  and 0x110 with a subtract and one comparison. The nested form stays.
* **Battle rewards.** This file had 32 temporary-name occurrences and
  early-build differences. The debug path first chooses a reward slot or
  a free inventory slot. The ability table has dimensions [7][2][8].
  Direct multidimensional indexing changes the address calculation at
  0x398. The flat strides now state the number of entries per owner and
  kind. An unsigned inventory bound changes `slti` to `sltiu` at 0xba4.
  The empty countdown at 0x178–0x198 emits instructions. Distill Move
  also has an empty branch that suppresses the Ability fallback.
* **TIM2 loader.** This combined a void-pointer walk, palette casts and an
  unknown function. Two groups of eight colors occupy the starts of
  adjacent rows. Transparent colors lose RGB before conversion. Alpha 1
  rounds to zero while retaining RGB. A host test exercised all 256 alpha
  values and both buffer guards. Removing the mask before the shift drops
  a load and AND at the start of the conversion. The last eight bytes,
  `func_0019FBF8`, return -1. No caller identifies the operation.
* **Korean textured quads.** The second highest goto density among the
  270 files provides an isolated loop with one pin and one barrier. The denser
  menu case already has [control flow evidence](GOTO_EVIDENCE.md).
  A while loop, a for loop with break and a do loop with break each grow
  the frame from 160 to 176 bytes. Unpinning the vertex pointer exchanges
  t9 and s6 at 0xe4 and 0xec. Dropping the barrier saves s0 before s5.
  The register list now spells out ST, RGBAQ and XYZF2 for each vertex.
  The literal 0x1e0 is stringified by the store macro. The scratch header
  checks that the triangle count starts there.
* **World map.** The highest density of literal pointers in the menu
  sample came from three uses of the same file buffer. The buffer getter
  in `to_menu_data.c` supplies its address and size. Early message loading
  and the later DVD request share the buffer. The file ID and screen ID
  are both 23 and now have separate names. State names describe the
  transitions. Early builds pass a single place argument to the dictionary
  lookup, so the EE prototype stays. The task callback casts match the
  generic procedure table.

## Overlay names

The original estimate of about 50 mixed several kinds of symbols. Searching
C files, headers and included fragments, excluding comments and strings,
found 30 occurrences of 22 distinct numeric `ovl_` or `fn_ovl_` identifiers
at the starting commit. All 22 are gone. Descriptive helpers such as
`ovl_face_normal` keep their names.

* **33 definitions** have individual evidence in the last 33 entries added
  to [the function map](../config/overlay_names.tsv). These include 16
  numeric `ovl_` functions, six macro-defined `func_` entries and 11 inline
  wrappers. Seven of the 16 instantiate the multi-hit director, three
  start individual strikes, one advances Burst Breath through its targets
  and five have known stub roles.
* **16 import spellings** changed. Six account for the rest of the 22.
  The two Spiral Cut variants and the Zanarkand debris scene reach the same
  optional hook. Bribe dispatches the flee task on success. The animated
  particle initializer queues the pool update, including the gated variant
  in the Wakka effects. Its manifest has 63 bindings including the default.
  Each retained its own address.
* The other imports include the character accessors in Fire, Anima Dismiss
  and AeroSpark. The forwarders resolve to offsets 0x1a48, 0x1ba0 and
  0xfa0 in the respective character units. Energy Ray uses the same vector
  and matrix constructors as its camera code. The Thor's Hammer trackers
  bind a shared position sampler to the path or arc implementation. In
  Triumphant Grasp the thunk at 0x01b055d8 forwards to 0x01b06180.
  Compiling its character unit places `EgoChr_calc_elements` at +0x50
  from 0x01b06130.
* **19 assembly labels** for the player summon of Anima were already
  named in the enemy summon and in the common C declarations. With the
  manifest keys aligned, both use the same declarations. This removed
  35 redundant assembly aliases including the unchanged data names.

The remaining address inventory includes 93 direct empty `void func_…(void)`
bodies and 30 macro bindings of empty OPUS callbacks. Nearby names or
position between two routines cannot establish the purpose of an unused
hook. The same address can denote different functions in different
containers. These counts describe source occurrences, not unique linked
functions. A separate count of eight-digit `func_` spellings in overlay C,
headers and fragments fell from 231 distinct strings to 217. No runtime
claim is made for the unidentified ones.

## Remaining effort

The same scan over all .c files, including .inc.c fragments, gives the
following workload. The first row excludes the nine pilot files. The
second includes the remaining hits in files touched by the overlay renames.

| Scope | Files with hits / total | Lines in those files | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Hits |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| src including SDK | 198 / 516 | 156,229 | 134 | 66 | 315 | 449 | 412 | 198 | 0 | 461 | 127 | 143 | 2,305 |
| overlays | 323 / 3,400 | 31,516 | 50 | 47 | 297 | 608 | 0 | 0 | 0 | 251 | 48 | 54 | 1,355 |

For planning, assign each file once, to the first applicable row. Minutes
are estimates of active work on this machine with the toolchain ready,
including local object comparisons. Larger files and single-use symbols
need more investigation than the dense, repetitive pilot cases.

| First applicable work | src files | Min/file | Overlay files | Min/file |
|---|---:|---:|---:|---:|
| Branches, register constraints or barriers | 103 | 8–24 | 132 | 5–20 |
| Address names, pointer literals or raw fields | 80 | 5–18 | 191 | 3–12 |
| Only compiler-style local names | 15 | 2–6 | 0 | — |

The arithmetic gives **21–67 active hours for src** and **21–82 for
overlays** for a first pass over the flagged files. Allowing 20–35% for
shared declarations, integration and reviewing exceptions gives roughly
**25–90 hours for src** and **25–111 for overlays**. This assumes one worker
and the same standard of evidence. A caller in another release may settle
several files at once. A single unresolved callback or register-sensitive
loop can consume much longer than the upper per-file allowance.

A broader review must also sample the 318 and 3,077 files without hits.
Screening just those at 1–3 minutes per resident file and 15–60 seconds
per overlay file adds about 5–16 and 13–51 hours respectively, before
any newly identified edits. The scanner misses contextual issues such as
unnamed state numbers, arguments and header-only declarations. These are
planning ranges for a pass that documents exceptions. They cannot predict
how long it would take to identify every symbol, prove every cast
unnecessary or establish unknown semantics by runtime tracing.

## Verification

The pilot used the decompilation tree only. All source edits were manual.
The register and scheduling experiments used the EE compiler and disassembly.
The two focused host exercises used temporary C harnesses against repository
sources. No port or emulator session was needed.

For each resident change I compared the affected object with its starting
version under the corresponding release flags. The only intentional change
to the raw resident object files was the string table spelling of the
external shell routine. Comparing after accounting for that one spelling
left the object bytes unchanged. The two Korean-only units were checked
with the International flags. The final quad pass was recompiled against
the exact object already used in the International check. For overlay edits
I compared compiled text, definition offsets and relocation positions and
types. I separately checked for duplicate manifest keys and verified every
value against the original manifest. I ran the full ten-release verification
once after the per-change checks to validate the symbol bindings.

* **Resident code.** The PAL Ninja build and image packer matched all
  4,731,160 bytes. Regional EE verification, VU1 verification and the
  assembly pass produced ten complete main ELF files across nine layouts.
  A direct read of each rebuilt file matched its own local reference and
  recorded SHA-256. The six distinct sound drivers matched across all ten
  releases. The eight other entries in [progress.json](progress.json)
  remain unverified.
* **Battle effects.** 3,441 compiled object variants covered 4,173 effect
  instances across the ten releases. All 720,184 discovered function
  instances and 124,175,472 discovered code bytes matched. These totals
  include repeated code. They do not measure other parts of the discs.
  The source-name checker covered 4,101 files.
* **PAL shifts.** The control relink left all 584 effect containers
  unchanged. The packed control ELF and the +256, +320 and +8192 packed
  ELF files match the earlier rename build. The complete effects report
  including the three shifted digests also matches. This check covers
  relinking and makes no new gameplay claim.
* **Reporting.** The source counts and README were refreshed with the
  project's reporting functions. Compiler probes against the baseline
  gave unchanged inline assembly classifications for 92 resident and
  49 overlay compilations. The release totals were retained. In the full
  tracked tree the register pin count fell from 201 to 196 and the empty
  barrier count from 211 to 210.
* **Host limitation.** Plain host Clang with `FFX_TARGET_INTL` enabled
  rejects the explicit MIPS registers in `op_deferred.c` and the included
  `op_bucket.h`. The same check failed on the baseline. The other touched
  resident units passed this syntax check.
* **Tests.** Both runs of the 268-test suite passed. The host skipped 14
  tests and the build container skipped 20. The two skip sets were disjoint.
  The host emitted a resource warning for a file opened in the unchanged
  `tools/ffxsyms.py`. The effect-name checker, README check and independent
  recalculation of the source counters passed.

Elapsed time was about 39 minutes, including selection, setup, experiments,
overlay work, verification and reporting. The resident file estimates
account for about 17 minutes. Overlay tracing, edits and local comparisons
took about nine minutes. The full regional build took about 19 minutes and
the effect build and relinks about ten minutes. Those jobs ran in parallel
with source review and reporting.

## Batch 1 · Battle

From `f912d7d34c`, the 24 files include all 17 with pilot hits and seven
related units that use the same fields or had unclear arguments. The ten
counters fell from **259 to 11**. The extra Args column counts occurrences
of `argN` and `aN` in code, including uses. Another 101 occur in five files
outside this batch, mostly `ms_native_action.c` and `ms_reward.c`.
Minutes include local checks and overlap across contributors.
A dash still means zero before and after.

| File under src/game/battle | Lines | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Args | Min | Finding or constraint |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| ms_battle_loop.c | 1781 → 1832 | – | – | – | – | – | – | – | – | – | – | – | 8.5 | Shared queue states. Mask casts preserve immediate loads. |
| ms_camera.c | 2407 → 2435 | 4 → 0 | – | – | – | 8 → 0 | – | – | – | – | – | 44 → 0 | 9 | Field offsets keep the track loop's index and spills. |
| ms_chr_init.c | 838 → 862 | – | – | – | – | – | – | – | – | – | 1 → 0 | – | 4.5 | Setting the idle probability independently removes a barrier. |
| ms_chr_param.c | 253 → 261 | – | – | – | – | – | – | – | – | – | – | 12 → 0 | 3.75 | CTB prediction distinguishes fixed and ticking durations. |
| ms_chr_stat.c | 2536 → 2592 | – | – | – | – | – | – | – | – | – | – | 41 → 0 | 7.25 | Signed byte views preserve script reads with lb. |
| ms_command.c | 1088 → 1091 | – | – | – | – | – | – | – | – | 1 → 1 | – | 2 → 0 | 8 | Sep28 needs a1 for andi in the delay slot. |
| ms_damage_apply.c | 1250 → 1268 | – | – | – | – | – | – | – | 1 → 0 | – | – | 21 → 0 | 8 | Sharing the final motion test avoids an extra 8 bytes on JP. |
| ms_damage_calc.c | 2451 → 2471 | – | – | – | – | 16 → 0 | 36 → 0 | – | – | – | – | 288 → 0 | 12 | Named formula inputs, hit flags and kill counters. |
| ms_effect.c | 953 → 946 | – | 3 → 0 | 1 → 0 | – | – | – | – | – | – | 2 → 2 | – | 5.5 | Both barriers prevent duplication of JP's shared epilogue. |
| ms_effect_common.c | 804 → 796 | – | 1 → 0 | – | – | 33 → 0 | 46 → 0 | – | – | 1 → 0 | – | 25 → 0 | 5 | The Sep28 path no longer needs s2 pinned. |
| ms_inventory.c | 418 → 418 | – | – | 2 → 2 | – | – | – | – | – | – | – | – | 2.5 | Two uncalled stubs read a player row and return 100. |
| ms_limit.c | 1166 → 1171 | 1 → 0 | 2 → 0 | – | – | – | – | – | – | – | – | – | 6.5 | Mix uses the fixed EE buffer for group 13, file 32. |
| ms_load.c | 879 → 899 | – | – | 2 → 0 | – | – | – | – | – | – | – | 2 → 0 | 4.25 | The OPM assertion identifies the battle character count check. |
| ms_motion_event.c | 759 → 799 | – | – | 1 → 0 | – | – | – | – | – | – | – | 18 → 0 | 6 | Sep28 identifies the motion binary printer. |
| ms_move.c | 911 → 924 | – | – | – | – | – | – | – | – | – | – | 44 → 0 | 6 | Shared vector and spline types preserve all four lanes. |
| ms_native.c | 1585 → 1599 | – | – | 1 → 0 | – | 42 → 0 | – | – | – | – | – | 26 → 0 | 5.5 | Paired aeon commands with their action events. |
| ms_native_action_effect.c | 153 → 153 | – | – | – | – | – | – | – | – | – | – | – | 1.5 | Uses the same reel entry as the Overdrive code. |
| ms_native_motion.c | 842 → 851 | – | – | – | – | 25 → 0 | 23 → 0 | – | – | – | – | 31 → 0 | 4 | Named motion arguments at the script stack boundary. |
| ms_number.c | 385 → 397 | – | – | – | – | – | – | – | – | – | – | 7 → 0 | 2.5 | Wait mode and clamp flag share a byte. |
| ms_save.c | 1286 → 1335 | – | – | 1 → 1 | 1 → 1 | – | – | – | – | – | – | 4 → 0 | 6.75 | No caller identifies the 128 bytes at save offset 0x3e4c. |
| ms_sound_load.c | 302 → 315 | – | – | – | 1 → 1 | – | – | – | – | – | – | – | 3.5 | D_00662EE8 is only cleared. No read establishes a role. |
| ms_target.c | 647 → 640 | – | – | 1 → 1 | – | – | – | – | – | – | – | 6 → 0 | 3 | The empty function at 0x1b8720 has no callers. |
| ms_turn.c | 1120 → 1137 | – | – | 2 → 2 | – | – | – | – | – | – | – | 2 → 0 | 9 | The sea setup calls two empty hooks in ynSea.c. |
| ms_vector.c | 397 → 403 | – | – | – | – | – | – | – | – | – | – | 2 → 0 | 2 | Double zero literals preserve EE comparisons and stores. |
| Total | 25211 → 25595 | 5 → 0 | 6 → 0 | 11 → 6 | 2 → 2 | 124 → 0 | 105 → 0 | – | 1 → 0 | 2 → 1 | 3 → 2 | 575 → 0 | 134.5 | |

Outside the table, `chr/ch_draw.c` only renames the definition of
`Ch_CheckNbBattleChr` (one more `func_` removed). The seven-digit debug
references in the loop, camera, effect and loader still lack resident
definitions. PAL file 10070 supplies the command records. File 10102,
rows 51–70, supplies the Overdrive mode names.
An action's motion type and its animation number are separate values.
For example, Steal and Mug select types 14 and 15 and play motions
0x28 and 0x29. The status code tests the latter pair.

## Batch 2 · Menu

The battle follow-up from `e0a741410f` cleared all 101 remaining argument
matches in five files. A sixth file, `ms_save.c`, shares the first Fury
command ID with the menu. It is outside the menu totals.

| File under src/game/battle | Lines | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Args | Min | Finding or constraint |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| ms_atel.c | 759 → 759 | – | – | – | – | – | – | – | – | – | – | 17 → 0 | 2 | System event and actor passed to the ATEL request. |
| ms_chr.c | 554 → 554 | – | – | – | – | – | – | – | – | – | – | 2 → 0 | 1 | Pending read flag agrees with the loader. |
| ms_formation.c | 438 → 438 | – | – | – | – | – | – | – | – | – | – | 2 → 0 | 1 | Party count selects the formation. |
| ms_native_action.c | 1654 → 1656 | – | – | – | – | – | – | – | – | – | – | 44 → 0 | 2.5 | Identified motion IDs, request actors and command filters. |
| ms_reward.c | 464 → 464 | – | – | – | – | – | – | – | – | – | – | 36 → 0 | 1.25 | Traced the defeated enemy and overkill reward table. |
| ms_save.c | 1335 → 1334 | – | – | 1 → 1 | 1 → 1 | – | – | – | – | – | – | – | 1 | Shared Fury ID. The unused address getter remains unidentified. |
| Total | 5204 → 5205 | – | – | 1 → 1 | 1 → 1 | – | – | – | – | – | – | 101 → 0 | 8.75 | |

The 30 menu files include all 28 with hits in the ten counters, plus
`to_prim.c` for alpha components and `tk_wshop.c` for shared shop constants.
The ten counters fell from **262 to 232**. All 14 Args matches here were
alpha components. The 136 jumps retain their [existing evidence](GOTO_EVIDENCE.md).
Minutes are approximate and overlap across contributors.

| File under src/game/menu | Lines | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Args | Min | Finding or constraint |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| to/mes.c | 1486 → 1494 | – | – | 1 → 1 | – | – | – | – | – | – | 1 → 1 | – | 6.5 | Sep28 swaps a3 and t0 without the dictionary barrier. Empty stub. |
| to/mes_draw.c | 987 → 994 | – | – | – | – | – | – | – | – | 1 → 1 | – | – | 3 | JP needs v1 for the palette decrement in the branch delay slot. |
| to/meswin_main.c | 1260 → 1248 | – | – | 1 → 1 | – | – | – | – | – | – | – | – | 7.25 | Early builds inline the shared update only with Select outside it. Empty stub. |
| tk/tk_draw.c | 1210 → 1215 | – | – | 2 → 2 | – | – | – | – | – | 1 → 1 | – | – | 4.25 | Without v1 the A+D store moves next to TEX1. Two empty stubs. |
| tk/tk_equip.c | 601 → 625 | – | – | – | – | – | – | – | 8 → 8 | – | – | – | 2.5 | HP and MP confirmation precedes model reload. Keep tail calls. |
| tk/tk_hdd.c | 90 → 94 | – | – | 1 → 1 | – | – | – | – | – | – | – | – | 1.5 | Registration confirms V5Proc. Uncalled function returns one. |
| tk/tk_ishop.c | 986 → 1006 | – | – | – | – | – | – | – | 9 → 9 | – | – | – | 5.25 | File 1 holds prices. Its size locates the stock table from file 3. |
| tk/tk_item.c | 2727 → 2735 | – | – | 6 → 0 | – | – | – | – | 23 → 23 | – | – | – | 10 | Typed target window. MenuPos casts preserve unaligned loads. |
| tk/tk_kaizou.c | 601 → 648 | – | – | 1 → 1 | – | – | – | – | – | – | 1 → 1 | – | 3.75 | Barrier keeps the result branch. Uncalled function returns one. |
| tk/tk_limit.c | 788 → 830 | – | – | 1 → 1 | – | – | – | – | 10 → 10 | – | – | – | 2 | Task access reaches beyond V5Proc. Uncalled function returns −1. |
| tk/tk_main.c | 957 → 965 | – | – | 5 → 5 | – | – | – | – | 3 → 3 | – | – | – | 5.25 | Named command and grid transitions. No callers identify five stubs. |
| tk/tk_name.c | 955 → 960 | – | – | – | 6 → 0 | – | – | – | – | – | 1 → 2 | – | 3.75 | Keyboard pages follow pointer order. One barrier per build, explained below. |
| tk/tk_result.c | 1581 → 1594 | – | – | – | 17 → 17 | – | – | – | – | – | 1 → 1 | – | 6.75 | Eight globals only written. Barrier keeps AP subtraction before xori. |
| tk/tk_save.c | 2757 → 2811 | – | – | 1 → 1 | 2 → 2 | – | – | – | 74 → 74 | 4 → 4 | 1 → 1 | – | 14.5 | Pins keep row and text registers. Stack slot keeps 1120 bytes. Empty stub and unused reset. |
| tk/tk_summon.c | 1262 → 1296 | – | – | – | – | – | – | – | 8 → 8 | – | – | – | 7 | Growth window uses both byte and word stats through an offset table. |
| tk/tk_wshop.c | 1297 → 1295 | – | – | – | – | – | – | – | – | – | – | – | 2 | Shares equipment loss flags and shop labels. |
| tk/tkmenuctrl.c | 1466 → 1493 | – | 7 → 0 | 3 → 2 | 6 → 6 | – | – | – | – | – | – | – | 4.5 | Named backup buffers. Two stubs and three globals only cleared. |
| to/to_btl_command.c | 1048 → 1057 | – | – | 18 → 18 | – | – | – | – | – | – | – | – | 4.5 | Eighteen constant returns have no known callers or callback slots. |
| to/to_btl_ctb.c | 565 → 586 | – | – | 7 → 7 | 4 → 4 | – | – | – | – | – | – | – | 3.25 | Removed nine casts. Seven stubs and two globals only cleared. |
| to/to_btl_hud.c | 1448 → 1493 | – | – | – | 3 → 0 | – | – | – | – | – | – | – | 13 | Signed HP and MP animation counters. Preserve the mixed-width Libra read. |
| to/to_btl_menu.c | 1001 → 1001 | – | – | 3 → 3 | 9 → 5 | – | – | – | – | – | – | – | 5.75 | Last cost slot aliases reserved MP. Two stubs, an unused setter and write-only data remain. |
| to/to_btl_target.c | 892 → 909 | – | – | – | – | – | – | – | – | 1 → 1 | – | – | 5.5 | Six releases need a0 to preserve the two cursor loads. |
| to/to_icon.c | 418 → 427 | – | – | – | – | – | – | – | – | – | 1 → 1 | – | 3 | Barrier keeps the V increment in the delay slot. |
| to/to_menu.c | 299 → 306 | – | – | 1 → 1 | 2 → 0 | – | – | – | – | – | – | – | 4 | Mode 2 flag follows paired writes. Empty stub. |
| to/to_menu_data.c | 210 → 210 | – | – | 3 → 1 | – | – | – | – | – | – | – | – | 3 | Named main work area and size getters. Empty stub. |
| to/to_packet.c | 430 → 431 | – | – | – | – | – | – | – | – | – | 1 → 1 | – | 3 | Four releases swap the item and glyph registers without the barrier. |
| to/to_prim.c | 313 → 313 | – | – | – | – | – | – | – | – | – | – | 4 → 0 | 2 | Named alpha channels and the hand sprite. |
| to/to_shape.c | 1706 → 1710 | – | – | 1 → 1 | – | – | – | – | – | – | – | 10 → 0 | 4 | Shared portrait and cursor IDs. Empty stub. Pad table bounds remain as shipped. |
| to/to_subcmd.c | 624 → 589 | – | – | – | – | – | – | – | 1 → 1 | – | – | – | 4.75 | Four prompts share setup. Moving the style into the helper grows the frame. |
| to/to_text_packet.c | 616 → 616 | – | – | 1 → 1 | – | – | – | – | – | – | – | – | 2.25 | Single glyph needs the original store order. No caller identifies 0x2edc. |
| Total | 30581 → 30951 | – | 7 → 0 | 56 → 47 | 49 → 34 | – | – | – | 136 → 136 | 7 → 7 | 7 → 8 | 14 → 0 | 147.75 | |

Menu 15 writes a SaveFile through `MenuSave_McWrite`. Menu 16 reads one
through `TkMcRead`. The old PC correspondence `TOLoadMenuOpen` pointed
to the writer. The PS2 names follow the card operations.

In `tk_name.c` the fixed-column path reserves an output register for
the offset. The variable-column path only needs the plate in memory.
The two alternatives avoid reading an uninitialized offset. Each build
still emits one empty asm statement here.

## Batch 3 · ATEL and field

From `4a22c88be8`, the 30 files cover every ATEL and Sphere Grid unit
with a hit in the ten counters, plus related command and setup code.
The ten counters fell from **378 to 61**. All **139** Args matches
are gone. Minutes include local checks and overlap across contributors.

| File under src/game | Lines | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Args | Min | Finding or constraint |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| atel/atel_actor.c | 1009 → 1013 | – | – | 2 → 1 | 22 → 0 | 11 → 0 | 9 → 0 | – | – | – | 2 → 2 | – | 7 | Error checks need separate branches and a shared return. No caller identifies the float at 0x28. |
| atel/atel_actor_work.c | 98 → 96 | – | – | – | – | – | – | – | – | – | – | – | 1 | Compact triggers use smaller work areas. Simplified choice bounds. |
| atel/atel_battle.c | 1640 → 1654 | – | – | 4 → 2 | – | 3 → 0 | – | – | 1 → 1 | 1 → 1 | – | 6 → 0 | 8 | Music fallthrough changes two instructions. Sep28 needs s3. Two calls to an empty sound hook. |
| atel/atel_callback.c | 107 → 107 | – | – | – | – | – | – | – | – | – | – | 2 → 0 | 1 | The last queue entry holds the null callback. |
| atel/atel_cmd_bind.c | 935 → 943 | – | – | 4 → 4 | – | 10 → 0 | 6 → 0 | – | – | – | – | – | 2.5 | Shared attachment slots. Four dispatch entries still lack a proven purpose. |
| atel/atel_cmd_config.c | 177 → 179 | – | – | – | – | – | – | – | – | – | – | – | 2 | Sep28 reloads the attachment after logging. Options 14–15 select the grid. |
| atel/atel_cmd_control.c | 482 → 505 | – | – | 2 → 2 | – | – | – | – | – | 3 → 3 | – | – | 4 | Line endpoints need f22 and two v0 bindings. Only writes are known for 0x44 and 0x4c. |
| atel/atel_cmd_display.c | 85 → 90 | – | – | – | – | – | – | – | – | – | – | – | 1 | Display offsets, fade length and map entrance coordinates. |
| atel/atel_cmd_field.c | 2463 → 2528 | – | – | 2 → 2 | 4 → 4 | – | 14 → 0 | – | – | – | – | 14 → 0 | 15 | Named 19 primer scan states. Natives 0221 and 0222 index two unidentified word tables. |
| atel/atel_cmd_interact.c | 538 → 515 | – | – | – | – | – | – | – | – | – | – | 10 → 0 | 2.5 | Shared affection limits and equipment slot IDs. |
| atel/atel_cmd_msg.c | 340 → 342 | – | – | – | – | – | – | – | – | – | – | – | 2 | Native 0067 pushes width and height from a packed size. |
| atel/atel_cmd_music.c | 206 → 212 | – | – | – | – | – | – | – | – | – | – | – | 2 | Corrected three map switches using their setters and draw order. |
| atel/atel_cmd_screen.c | 164 → 164 | – | – | 1 → 1 | – | – | – | – | – | – | – | – | 1 | Shared fade colors. Empty hook before 4000. |
| atel/atel_cmd_turn.c | 94 → 97 | – | – | – | – | – | – | – | – | – | – | – | 2 | Yaw sign and half-turn threshold select one of four motions. |
| atel/atel_ctrl.c | 988 → 988 | – | – | – | – | – | – | – | – | 1 → 0 | – | 13 → 0 | 4 | Named setup fields and window states. Removed a Sep28 pin. |
| atel/atel_debug_items.c | 179 → 180 | – | – | – | – | – | – | – | – | – | – | – | 3 | Reusing the file ID for the buffer preserves s3 and s4. |
| atel/atel_event.c | 1387 → 1392 | – | – | 8 → 8 | 16 → 2 | – | – | – | – | – | – | – | 4 | Capture columns need byte strides. Empty hooks, a debug thunk, a sound stub and a cleared pair remain. |
| atel/atel_event_actor.c | 233 → 223 | – | – | – | – | 12 → 0 | – | – | – | – | – | 8 → 0 | 3 | A save area is a single ID or a list. Sharing a0 preserves the delay slot. |
| atel/atel_field.c | 1157 → 1157 | – | – | 2 → 1 | – | 7 → 0 | 5 → 0 | – | – | – | – | – | 6 | Sep28 confirms the PC trace. Direct attachment indexing moves the shift. Empty sound hook. |
| atel/atel_map.c | 1031 → 1028 | – | – | – | – | – | – | – | – | 1 → 1 | – | – | 6 | Sep28 swaps v0 and v1 in the retained sound lookup. Both cache branches survive. |
| atel/atel_native.c | 565 → 572 | – | – | – | – | – | – | – | – | 1 → 1 | – | 4 → 0 | 3 | Sep28 keeps the expected HDD status in s1 across configuration calls. |
| atel/atel_script.c | 2675 → 2731 | – | – | – | – | – | – | – | 8 → 8 | 2 → 2 | 1 → 1 | 10 → 0 | 14 | Wait rechecks, breakpoint dispatch and shared exits constrain branches. Pins keep stack and constant offsets live. |
| atel/atel_shape.c | 388 → 372 | – | – | – | – | – | – | – | – | – | – | 2 → 0 | 3 | Shared sprite bounds. Red and green clamp in place to preserve argument registers. |
| atel/atel_signal.c | 698 → 709 | – | – | – | – | 47 → 0 | – | – | – | – | – | 8 → 0 | 4 | Shared signal priorities, wait policies and encounter gates. |
| atel/atel_text.c | 54 → 56 | – | – | 2 → 2 | – | – | – | – | – | – | – | – | 1.5 | JP has one table with two offsets and two empty hooks. |
| abm/abmap_2d.c | 703 → 716 | – | – | 3 → 3 | – | – | – | – | – | – | – | 17 → 0 | 5 | Named particle transforms and selection inputs. Three empty hooks. |
| abm/abmap_data.c | 1283 → 1303 | – | 1 → 0 | – | 76 → 0 | – | – | – | – | – | – | 26 → 0 | 8 | Named grid textures, icons, starting nodes and stat records. |
| abm/abmap_draw.c | 2209 → 2209 | 6 → 0 | 4 → 0 | 1 → 1 | 18 → 0 | – | – | – | 3 → 3 | 1 → 1 | 1 → 1 | 6 → 0 | 14 | Loop entries and animation share branches. Halo draw needs a1 and a barrier. One libgcc call. |
| abm/abmap_main.c | 1993 → 2024 | – | 5 → 0 | – | 42 → 0 | – | – | – | 3 → 3 | – | – | 6 → 0 | 11 | Removed 15 precision directives. Three jumps and work-relative indexing preserve code layout. |
| abm/nkz_balance.c | 387 → 400 | – | – | – | – | – | – | – | – | – | – | 7 → 0 | 3 | Fury spell indices, equipment price inputs and growth costs. |
| Total | 24268 → 24505 | 6 → 0 | 10 → 0 | 31 → 27 | 178 → 6 | 90 → 0 | 34 → 0 | – | 15 → 15 | 10 → 9 | 4 → 4 | 139 → 0 | 143.5 | |

The Sep28 trace identifies native 021d as equipping Brotherhood. The
event sound table shares its record layout with the retained SEP list.
Underwater scaling applies to volume. Fade duration is passed separately.

Outside these totals, the Save and Load screens now follow the card
operation names. Inventory limits and table selectors live in
`inventory_ids.h`. TK startup and menu control use the shared save and
input fields. The effect and debug units follow the new symbol names.

## Batch 4 · Graphics

From `f9ac12d164`, the 20 highest totals in OP, YI and RC, including
Args and excluding the Korean pilot unit `op_deferred.c`. The ten
counters fell from **569 to 339**. Args fell from **473 to 25**.
All remaining Args hits are fields, 24 uses of the scratch word
`ScriptSub.a8` and one task frame slot `arg1`. Minutes include local
checks and overlap across contributors.

| File under src/game | Lines | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Args | Min | Finding or constraint |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| op/op_effect.c | 2056 → 2089 | – | – | 7 → 7 | – | – | – | – | 14 → 14 | 8 → 8 | 5 → 5 | – | 7.5 | Bind handles and list ownership. The free list fill and shared exits depend on register order. |
| op/op_main.c | 1000 → 1012 | – | – | 21 → 20 | – | – | – | – | 3 → 3 | – | – | – | 7 | Shared viewer program and 64-byte flag bank. First-fit search and cue handling share exits. |
| op/op_md.c | 2656 → 2642 | 4 → 0 | 1 → 0 | 8 → 7 | – | – | – | – | 55 → 55 | 35 → 35 | 38 → 38 | – | 14 | Typed strip, deferred request and shape depth. Loop alignment and the clip address allocation constrain dispatch. |
| op/op_ot.c | 564 → 573 | – | 4 → 0 | – | 4 → 4 | – | – | – | – | 5 → 5 | 11 → 11 | 24 → 0 | 6 | VRAM transfer packets and callback phases. Two globals are only cleared. Each tested VRAM barrier changes scheduling when removed. |
| op/op_scratch.c | 510 → 517 | 2 → 0 | 2 → 0 | 19 → 19 | – | – | – | – | – | 5 → 4 | 3 → 3 | – | 3 | Scratch dump and FIFO slots. Ring indexing needs four bindings. Debug hooks forward into unloaded code. |
| op/opp_anim.c | 840 → 848 | – | – | – | – | – | – | – | 5 → 5 | 4 → 4 | 6 → 6 | 9 → 7 | 4 | Haze and restart commands. Combining restart conditions reverses the delay slot. Releasing s4 trims 16 frame bytes. |
| op/opp_model.c | 771 → 783 | – | – | 2 → 2 | – | – | – | – | – | 4 → 4 | 3 → 3 | 45 → 13 | 4 | Draw flags and light rows. Grouping clears changes the counter register. Two empty hooks. |
| op/opu/opu_battle.c | 2665 → 2730 | – | 3 → 0 | 4 → 4 | – | – | – | – | 7 → 7 | 2 → 1 | 4 → 4 | 8 → 3 | 12.25 | Encounter, shadow and ray packets. Removed JP s3. Preserved the shadow FIX write at +0x34 and the wave opacity register. |
| op/opu_color.c | 1017 → 1074 | – | – | 2 → 2 | – | – | – | – | 10 → 10 | 4 → 4 | 4 → 4 | 8 → 1 | 8.5 | Shared shade and alpha paths. A zero operand retains the previous light source. |
| op/opus.c | 1081 → 1117 | – | – | – | – | – | – | – | 14 → 14 | 3 → 3 | 3 → 3 | – | 3.5 | Execution lists, arithmetic and resource keys. Loops change alignment. Scale and flags swap without v0. |
| rc/bg/rcbgDebug.c | 1363 → 1312 | 14 → 0 | – | 5 → 5 | 2 → 0 | 11 → 0 | – | – | – | 2 → 2 | 2 → 2 | 33 → 0 | 10 | Layer depths, skeleton and texture preview. The rectangle needs both bindings, barriers and 16 bytes of frame padding. |
| rc/bg/rcbgFP.c | 562 → 555 | – | – | – | – | 3 → 0 | – | – | – | – | – | 23 → 0 | 9 | Sea work and transforms shared with Yanagi. Kept separate frame 75 attachment locals. |
| rc/bg/rcbgMain.c | 315 → 310 | – | – | – | 26 → 0 | – | – | – | – | – | – | – | 3.5 | Identified 13 map chunk tags from the strings compared by the loader. |
| rc/rcefBattle.c | 864 → 876 | – | – | – | – | 8 → 0 | – | – | – | – | – | 95 → 1 | 6.5 | Character anchors, cue ownership and movement. Kept the shared frame operand and the unknown argument at +0x14c. |
| rc/rcefMain.c | 1158 → 1050 | – | 1 → 0 | 1 → 0 | – | 21 → 0 | 12 → 0 | – | – | – | – | 75 → 0 | 10.5 | Fade packets, task flags and object reset. Debug context shares the last overlay header slot at +0x3c. |
| yi/yiArc.c | 1457 → 1445 | – | – | 2 → 2 | – | 20 → 0 | – | – | 1 → 1 | – | 1 → 1 | 37 → 0 | 10 | Frame and GS transfers. Keep TRXDIR ordering and the two indistinguishable texture page copies. |
| yi/yiAtelFp.c | 292 → 288 | – | – | – | – | 27 → 0 | – | – | – | – | – | 31 → 0 | 2.5 | Map object passes and script parameters. Bit 0x10 selects the first pass. |
| yi/yiImage.c | 920 → 940 | 2 → 0 | – | 2 → 2 | 26 → 0 | 6 → 0 | – | – | – | 1 → 1 | – | 8 → 0 | 6 | Identified 13 pixel format strings. TIM2 v1 width requires a0. Empty hooks remain. |
| yi/yiOmd.c | 1425 → 1501 | 22 → 0 | – | 1 → 1 | – | – | – | – | – | – | 4 → 4 | 44 → 0 | 12 | VIF decoder, packet nodes and bounds. Nested group access changes 42 instructions at initialization. A layout check ties the word view to the shared group. |
| yi/yiOmdTex.c | 864 → 830 | – | – | – | – | 8 → 0 | – | – | – | – | – | 33 → 0 | 7.5 | Map texture projection uses the shared OMD layouts. The unset sc_bits case is preserved. |
| Total | 22380 → 22492 | 44 → 0 | 11 → 0 | 74 → 71 | 58 → 4 | 104 → 0 | 12 → 0 | – | 109 → 109 | 73 → 71 | 84 → 84 | 473 → 25 | 147.25 | |

The field at +0x18 in the extended OMD group supplies CLAMP_1. PAL `op_md_spr_init`
writes register 8 at scratch +0x158 in its return delay slot (0x2b7588).
The second TEX0 follows that pair. The two development addresses at
0x06800000 and 0x06c00000 are shared workspaces outside retail RAM.
The [dispatch comparisons](GOTO_EVIDENCE.md) explain the backward jumps.
In `op_md_path3_clip`, removing the repeated barriers changes register
allocation even when the instruction count stays fixed.

One boundary needs separate review. The last 0x60 bytes assigned to
`g_YiAsciiFont8x16` start at PAL 0x187200, just before `yiHermiteVec4`.
The 24 instructions evaluate the same Hermite basis for one scalar.
Each of the ten ELFs has one copy. No direct jump or aligned pointer
to its entry was found. The font extent and code totals are unchanged.

## Batch 5 · System, movies and sound

From `56570c54bb`, 19 files: memory, pads, the ID map, the movie player,
the CD library and the EE side of the sound driver. The ten counters fell
from **189 to 140**. Args fell from **398 to 4**. No time was recorded
per file. About 65 other files changed only because shared fields,
functions or constants got names.

| File under src/game | Lines | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Args | Finding or constraint |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| chr/ch_effect_packet.c | 207 → 201 | – | – | – | – | – | – | – | – | – | – | 21 → 0 | Packet fields and draw parameters. |
| chr/tex_anim.c | 608 → 605 | 1 → 0 | – | – | – | – | – | – | – | – | – | 36 → 0 | Animation modes. One offset read became a field. |
| chr/tex_anim_channel.c | 77 → 77 | – | – | – | – | – | – | – | – | – | – | 10 → 0 | Channel arguments. |
| libmscd.c | 1919 → 1943 | – | – | – | 1 → 1 | – | – | – | 10 → 10 | – | – | 84 → 0 | Request kinds, index words, log modes. The jumps and one label stay. |
| main/mem.c | 1159 → 1161 | – | – | 2 → 1 | 31 → 31 | – | – | – | 5 → 5 | – | – | 10 → 0 | Heap owners and the block header. The remaining data names are message strings. |
| main/sg_dump.c | 110 → 91 | – | – | 9 → 0 | – | – | – | – | – | – | – | 4 → 0 | Named nine developer dump functions. |
| main/sg_idmap.c | 518 → 485 | – | – | – | – | – | – | – | – | – | – | 32 → 0 | Draw modes and packets. Vertices go through one helper. |
| movie/movie_audio.c | 388 → 388 | – | – | 1 → 1 | – | – | – | – | – | – | – | – | Sound buffer states and header fields. |
| movie/movie_cd.c | 271 → 271 | – | – | – | – | – | – | – | – | – | – | 3 → 0 | Ring buffer and sector counts. |
| movie/movie_str.c | 1943 → 1979 | 5 → 0 | 2 → 2 | – | – | – | – | – | 2 → 2 | 2 → 2 | 5 → 5 | 9 → 0 | IPU commands and work flags. Fields that are only cleared are called unused. |
| movie/movie_upload.c | 295 → 308 | – | – | – | – | – | – | – | – | 1 → 1 | 5 → 5 | 28 → 0 | DMA and GIF tag parameters. The barriers stay. |
| movie/moviefunc.c | 1421 → 1444 | – | 3 → 0 | 3 → 3 | 15 → 15 | – | – | – | 3 → 3 | 4 → 4 | 2 → 2 | 37 → 0 | Frame, sound and camera headers. Three literal addresses removed. |
| snd/snd_music.c | 259 → 261 | – | – | – | – | – | – | – | – | – | – | – | Frame counts, pitch and volume arguments. |
| snd/snd_stream.c | 433 → 448 | – | – | – | – | 20 → 0 | – | – | – | – | – | 18 → 0 | Sound effect handles and voice ids. |
| sqs/decode.c | 290 → 292 | – | – | – | – | – | – | – | – | – | – | 36 → 0 | Movie camera data. The spline part is unchanged. |
| sqs/sqs_rpc.c | 1504 → 1549 | – | – | 2 → 2 | 8 → 8 | – | – | – | – | – | – | 35 → 4 | RPC numbers, command ids and their arguments. The last four Args hits set a callback. |
| tk/tk_iop.c | 561 → 566 | – | – | 1 → 1 | 24 → 24 | – | – | – | – | – | – | 17 → 0 | Memory card paths and media types. The data names are strings, mostly module names. |
| tk/tk_pad.c | 892 → 933 | – | – | – | – | – | 10 → 0 | – | – | – | – | 18 → 0 | Pad states. The loop variables have names. |
| tk/tklib.c | 1386 → 1393 | – | – | 12 → 12 | – | – | – | – | – | – | – | – | File groups, program settings and the start map text. Twelve unknown calls stay. |
| Total | 14241 → 14395 | 6 → 0 | 5 → 2 | 30 → 20 | 79 → 79 | 20 → 0 | 10 → 0 | – | 20 → 20 | 7 → 7 | 12 → 12 | 398 → 4 | |

The names of the program settings follow the labels that the preview of
28 September prints when it reads its configuration file. The same bytes
are used in the later releases without the labels. The setting called
movie is the argument of the function that sets the spindle for streams.

The Japanese release has a different order of sound driver commands, so
the command ids depend on the release. The RPC numbers are the same.

## Batch 6 · Particle programs and small files

From `c1d833010a`, 37 files: particle programs, trails, the map renderer
and the remaining small files of the game. The ten counters fell from
**270 to 123**. Args fell from **265 to 0**. No time was recorded per
file. Other files changed only because shared fields or registers got names.

| File under src/game | Lines | Offsets | Pointers | func_ | D_ | temp_ | var_ | phi_ | goto | Pins | Barriers | Args | Finding or constraint |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| chr/ch_anim.c | 745 → 747 | – | – | – | – | – | – | – | – | – | – | 18 → 0 | Clip playback parameters. |
| chr/ch_draw_light.c | 273 → 273 | – | – | – | – | 5 → 0 | – | – | – | – | – | 12 → 0 | Light colors and parameters. |
| chr/ch_draw_tex.c | 264 → 265 | – | 2 → 2 | 1 → 1 | – | 6 → 0 | – | – | – | – | – | 2 → 0 | Texture loading. The two addresses left are VU1 memory and a debug pointer. |
| chr/ch_func_model.c | 288 → 288 | – | – | – | – | – | 8 → 0 | – | – | – | – | – | Model loop variables. |
| chr/ch_physics.c | 852 → 853 | – | 8 → 0 | 1 → 1 | 1 → 1 | – | – | – | – | – | – | 1 → 0 | Scratchpad base. Most fields still have offset names. |
| chr/chr.c | 1726 → 1727 | – | 2 → 2 | – | – | – | – | – | – | 4 → 4 | 2 → 2 | 18 → 0 | Timer registers and parameters. The jumps and pins stay. |
| chr/tex_anim_old.c | 416 → 416 | – | – | – | – | – | – | – | – | – | – | 17 → 0 | Animation tracks and channels. |
| hddcopy.c | 1811 → 1811 | 1 → 1 | – | – | – | – | – | – | 9 → 9 | 3 → 3 | 3 → 3 | 7 → 0 | Disk header sizes. The jumps stay. |
| main/sg_filter.c | 743 → 743 | – | – | – | – | 11 → 0 | – | – | – | – | – | – | Kinds and parameters of the screen filters. |
| main/sg_main.c | 822 → 822 | – | – | 4 → 4 | – | 5 → 0 | – | – | – | – | – | – | Frame loop variables. |
| main/sggs_packet.c | 359 → 359 | – | – | – | – | – | – | – | – | – | – | 6 → 0 | Coordinates. |
| op/opp_anim.c | 962 → 962 | – | – | – | – | – | – | – | 5 → 5 | 4 → 4 | 6 → 6 | 7 → 0 | The scratch word of the effect script. |
| op/opp_model.c | 940 → 940 | – | – | 2 → 2 | – | – | – | – | – | 4 → 4 | 3 → 3 | 13 → 0 | The scratch word of the effect script. |
| op/opu/opu_model.c | 1285 → 1285 | – | – | – | – | – | – | – | 4 → 4 | – | – | 12 → 0 | The scratch word of the effect script. |
| op/opu/opu_unit.c | 1012 → 1012 | – | – | 1 → 1 | – | – | – | – | 3 → 3 | 1 → 1 | – | 6 → 0 | The scratch word of the effect script. |
| particle/eiProg/pppField.c | 1466 → 1472 | 1 → 1 | – | – | 16 → 16 | 3 → 0 | – | – | 1 → 1 | – | – | 18 → 0 | Spaces, slots and attachments. The data names are shared tables. |
| particle/eiProg/pppMain.c | 691 → 691 | – | – | – | – | – | – | – | – | 2 → 2 | – | 4 → 0 | Start parameters. Two pins stay. |
| particle/eiProg/pppMaterial.c | 928 → 957 | 41 → 0 | – | – | – | – | – | – | 1 → 1 | – | 2 → 2 | – | Refraction and bump map types replaced 41 offset reads. |
| particle/keShapeTrail.c | 454 → 454 | 2 → 2 | – | – | – | – | – | – | 3 → 3 | – | – | 3 → 0 | Slot parameters. |
| particle/keTrail.c | 2277 → 2285 | 4 → 0 | – | – | – | – | – | – | 3 → 3 | – | – | 26 → 0 | Trail flags, path and ribbon settings. |
| particle/pppDraw.c | 450 → 419 | 3 → 0 | – | 1 → 1 | – | – | – | – | – | – | – | 11 → 0 | Shape programs use the class and event types. |
| particle/pppDrawEx.c | 784 → 763 | 6 → 0 | – | – | – | – | – | – | – | – | – | 11 → 0 | Shape programs use the class and event types. Offset keys got a type. |
| platform/vu0_math.c | 379 → 379 | – | – | – | – | – | – | – | – | – | – | 9 → 0 | Camera matrix parameters. |
| rc/bg/rcbgGuide.c | 1231 → 1231 | – | – | 1 → 1 | – | – | – | – | – | – | – | 9 → 0 | Guide parameters. |
| rc/bg/rcbgPSim.c | 356 → 356 | – | – | – | – | – | – | – | – | – | – | 5 → 0 | Particle object parameter. |
| rc/bg/rcbgScene.c | 482 → 486 | – | – | – | – | – | – | – | – | – | – | 8 → 0 | Layer flags and the two sorted passes. |
| rc/dt/rcdtRsd2.c | 745 → 745 | – | – | – | – | 9 → 0 | – | – | – | – | – | – | Byte order helpers. |
| rc/ynBg.c | 783 → 783 | – | – | 3 → 3 | – | – | 12 → 0 | – | – | – | – | – | Loop variables. Most fields still have offset names. |
| snd/snd_load.c | 324 → 324 | – | – | 1 → 1 | – | – | – | – | – | – | 1 → 1 | 4 → 0 | Buffer parameters. |
| sqs/read_debug.c | 514 → 514 | – | – | – | – | – | – | – | 1 → 1 | – | – | 4 → 0 | File name parameters. |
| sqs/sqs_rpc.c | 1549 → 1552 | – | – | 2 → 2 | 8 → 8 | – | – | – | – | – | – | 4 → 0 | The standby callback. A note on the two playing queries. |
| tk/tk_atel_vector.c | 152 → 152 | – | – | – | – | – | – | – | – | – | – | 4 → 0 | Points of the radius test. |
| tk/tk_math.c | 821 → 821 | – | – | – | 1 → 1 | – | 17 → 0 | – | – | – | – | – | Loop variables. |
| yi/yiAnim.c | 665 → 665 | – | – | – | – | – | – | – | – | – | – | 8 → 0 | The render work. |
| yi/yiMap.c | 1270 → 1270 | – | – | 1 → 1 | – | – | – | – | – | – | 3 → 3 | – | Ripple and read buffer fields. |
| yi/yiRender.c | 1290 → 1290 | – | – | 2 → 2 | – | – | – | – | – | – | – | 12 → 0 | Buffer sizes, read and packet buffers. Many fields still have offset names. |
| yi/yiRipple.c | 581 → 582 | – | 2 → 1 | – | – | 8 → 0 | – | – | – | – | – | 6 → 0 | Ripple settings. The value left is a GS register address. |
| Total | 30690 → 30694 | 58 → 4 | 14 → 5 | 20 → 20 | 26 → 26 | 47 → 0 | 37 → 0 | – | 30 → 30 | 18 → 18 | 20 → 20 | 265 → 0 | |

Two sound driver queries have names that do not fit their behavior. The
driver marks a separately loaded effect with bit 31 of its number.
SqsSeSeparatePlaying looks for the number without that bit, and
SqsSeBlockPlaying sets it. The names stay and a comment says so.

## Batch 7 · Field names

From `60f8f3318c`, 18 files. The ten counters do not see fields that are
named after their offset, for example `v50` or `f6C`. This batch counts
them: uses of a field with one or two letters and a hexadecimal offset, outside
comments. They fell from **1451 to 150**. No time was recorded per file.
Other files changed only because they use the same types.

| File under src/game | Offset-named field uses | Finding or constraint |
|---|---:|---|
| battle/ms_camera.c | 405 → 0 | Points, goals, fades, shake and roll. The look-at point and the eye share one type. |
| battle/ms_move.c | 30 → 2 | Direction, turn delta and the height share of a move. |
| chr/ch_bind.c | 27 → 0 | Counters that alternate step sounds. |
| chr/ch_calc.c | 48 → 1 | Mouth work and ground distance. |
| chr/ch_neck.c | 54 → 0 | Goal, weight, limits and blend of the neck. |
| chr/ch_physics.c | 47 → 0 | Cloth groups, colliders and anchors. One set of types replaces two, and no field is read by offset. |
| chr/ch_seq.c | 15 → 3 | Motion tables. |
| chr/chr.c | 33 → 16 | The rest belongs to file headers with unknown fields. |
| id/map_id.c | 17 → 4 | The cached triangle. |
| rc/bg/rcbgDebug.c | 98 → 1 | Layer size, scale, movement and parallax. |
| rc/bg/rcbgLoad.c | 20 → 2 | Layer and scene records. |
| rc/bg/rcbgScene.c | 63 → 0 | Shake and roll of the scene. Two duplicate types removed. |
| rc/ynBg.c | 68 → 0 | Script access to layers and scenes. |
| yi/yiAnim.c | 83 → 10 | Key frames and their targets. |
| yi/yiArc.c | 171 → 57 | File records. The unknown fields are only copied. |
| yi/yiMap.c | 96 → 3 | Object placement and saved state. |
| yi/yiOmd.c | 20 → 1 | Uses of the shared types. |
| yi/yiRender.c | 156 → 50 | Objects, packet nodes, fog and packets. Constants sent to VU1 keep offset names. |
| Total | 1451 → 150 | |

The flags of a background layer are unsigned in the script interface and
signed in the depth sort, so the sort has a cast. A name is given only if the
code shows what a field does. Fields that are copied or cleared but never
used keep their offset.

## Batch 8 · Parameters and offset-named functions

From `71efe4c32d`, 51 files. This batch counts three things outside comments:
uses of fields named after their offset, parameters with one letter, and
functions named after an offset or a bit that a file defines or calls. No time was
recorded per file. Other files changed only because they use the same names.

| File under src/game | Offset-named field uses | One-letter parameters | Offset-named functions | Finding or constraint |
|---|---:|---:|---:|---|
| battle/ms_atel.c | – | 55 → 2 | – | Requests to the battle scripts: controller, source and tag. Three kinds of script have names. |
| battle/ms_battle.c | 11 → 9 | 19 → 19 | – | Damage numbers and moving actors. |
| battle/ms_battle_loop.c | 14 → 3 | 22 → 22 | – | State of moving, evading and shattering actors. |
| battle/ms_camera.c | 12 → 12 | 101 → 5 | – | Camera, bank, shake and fade parameters. |
| battle/ms_chr_visible.c | – | 33 → 5 | – | Which part of the game asks for a change, and the value. |
| battle/ms_command.c | 7 → 6 | 6 → 6 | – | The running command. |
| battle/ms_damage_apply.c | 13 → 1 | 21 → 21 | – | Hit motion, evasion and the scripted command. |
| battle/ms_damage_calc.c | 6 → 3 | 44 → 44 | – | Hit motion state. |
| battle/ms_damage_info.c | – | 25 → 3 | – | Attacker and target. |
| battle/ms_effect.c | 10 → 0 | 10 → 10 | – | How an effect ends. |
| battle/ms_limit.c | 2 → 1 | 16 → 16 | – | The running command. |
| battle/ms_native.c | 3 → 0 | 15 → 15 | – | Moving actors. |
| battle/ms_native_motion.c | 4 → 0 | 13 → 13 | – | Mixed motions. |
| battle/ms_number.c | 4 → 0 | 1 → 1 | – | Pending numbers. |
| battle/ms_target.c | 2 → 0 | 7 → 7 | – | Target position in use. |
| menu/tk/tk_config.c | – | – | 14 → 0 | Handlers are named after the option, not its bit. |
| op/op_effect_run.c | 5 → 3 | – | – | Text block of the debug display. |
| op/op_main.c | 16 → 13 | 1 → 1 | – | Test text switch. |
| particle/eiProg/pppLens.c | 13 → 5 | 1 → 1 | – | Object and screen matrices. |
| particle/eiProg/pppMain.c | 3 → 3 | 17 → 17 | 3 → 0 | The three program callbacks. |
| particle/eiProg/pppMaterial.c | 7 → 5 | 1 → 1 | – | Object and screen matrices. |
| particle/eiProg/pppMatrix.c | 2 → 0 | 9 → 9 | – | Object and screen matrices. |
| particle/eiProg/pppPointLight.c | 16 → 6 | 2 → 2 | – | Object and screen matrices. |
| particle/eiProg/pppRibbon.c | 12 → 9 | 1 → 1 | – | Object and screen matrices. |
| particle/eiProg/pppYanagi.c | 30 → 8 | 54 → 54 | – | Cloth drawing options. |
| particle/keShapeTrail.c | 4 → 2 | – | – | Object and screen matrices. |
| particle/keTrail.c | 13 → 4 | 16 → 16 | – | Object and screen matrices. |
| particle/pppDraw.c | 62 → 8 | 15 → 15 | – | Object and screen matrices. |
| particle/pppDrawEx.c | 69 → 14 | – | – | Object and screen matrices. |
| particle/pppFieldShape.c | 11 → 4 | 39 → 39 | – | Object and screen matrices. |
| particle/pppLoop.c | 14 → 4 | 15 → 15 | – | Object and screen matrices. |
| particle/pppMirror.c | 22 → 2 | 20 → 20 | – | Object and screen matrices. |
| particle/pppPoint.c | 2 → 0 | 2 → 2 | – | Object and screen matrices. |
| particle/pppShapeTail.c | 4 → 2 | – | – | Object and screen matrices. |
| rc/bg/rcbgGuide.c | 22 → 1 | 35 → 35 | – | Model draw request and camera height. |
| rc/bg/rcbgLoad.c | 2 → 1 | 9 → 9 | – | Guide record. |
| rc/bg/rcbgModel.c | 37 → 17 | 4 → 4 | – | Model draw request, bounds and matrices. |
| rc/bg/rcbgScene.c | – | 16 → 16 | 4 → 0 | Shake and roll. |
| rc/ynBg.c | – | 45 → 3 | 14 → 0 | Script access to layers and scenes. |
| rc/ynSea.c | 4 → 0 | 11 → 3 | – | Sea handle, texture speed and flags. |
| sa/sa_menu.c | 26 → 26 | 3 → 3 | 170 → 0 | The table of conditions reads as a list of monster fields. |
| sa/sa_menu_cmd4.c | – | – | 1 → 0 | The price of a record. |
| sa/sa_menu_monster.c | – | – | 41 → 0 | Stats, elements and 25 status resistances. |
| sa/sa_menu_names.c | – | – | 98 → 0 | Drops, stolen items and abilities per character and kind of equipment. |
| sa/sa_menu_names_ext.c | – | – | 29 → 0 | The remaining equipment abilities. |
| yi/yiAtelColor.c | – | – | 1 → 0 | Script names of the scene shake and roll. |
| yi/yiAtelFp.c | – | – | 8 → 0 | Script names of the scene shake and roll. |
| yi/yiAtelPart.c | – | – | 3 → 0 | Script names of the scene shake and roll. |
| yi/yiAtelScene.c | – | – | 8 → 0 | Script names of the scene shake and roll. |
| yi/yiMap.c | 3 → 3 | 73 → 28 | – | File, map and color parameters. |
| yi/yiRender.c | 50 → 35 | 46 → 35 | – | Clip range and palette parameters. |
| Total | 537 → 210 | 823 → 518 | 394 → 0 | |

The help menu had about 170 getters such as `KernelGetSlotByte52`. Each returns
one field of a monster record, so its name now says which one, for example
`KernelMonsterMagicBreakResist` or `KernelMonsterAuronArmorAbility0`. The order
of the resistances comes from the battle code, which adds the same table to the
resistances of an actor.

An actor parameter named `a` stays, because all script functions use it.
Functions without a caller and without a body also keep their address names.

## Batch 9 · Character flags

From `82af33928f`, 21 files. A character has a word with 44 flags, and the code
used their bit numbers directly. `enum ChrFlagBit` in `types_chr.h` names all
of them. The table counts places with a bare flag number, and the uses of
offset-named fields and one-letter parameters as in batch 8.

| File under src/game | Bare flag numbers | Offset-named field uses | One-letter parameters | Finding or constraint |
|---|---:|---:|---:|---|
| atel/atel_script.c | – | 1 → 1 | 21 → 7 | Values, elements and spline position. |
| chr/cache.c | – | – | 28 → 3 | Kind and id of an entry. |
| chr/ch_anim.c | 9 → 0 | 1 → 1 | 7 → 7 | Interpolation and frame rate flags. |
| chr/ch_calc.c | 39 → 0 | 1 → 1 | 36 → 10 | Normals, movement and water flags. |
| chr/ch_draw.c | 25 → 0 | 39 → 39 | 38 → 9 | Draw list flags and the drawing switches. |
| chr/ch_func.c | 12 → 0 | – | 25 → 0 | Collision flags and the setters. |
| chr/ch_func_model.c | 7 → 0 | – | 16 → 16 | Cloth, clip mode and collision height flags. |
| chr/ch_neck.c | 8 → 0 | – | 6 → 6 | Which characters moved in this frame. |
| chr/ch_physics.c | 9 → 0 | – | 27 → 27 | Cloth and wind flags. |
| chr/ch_seq.c | 2 → 0 | 4 → 4 | 30 → 3 | Motion groups by kind, id and sub id. |
| chr/chr.c | 37 → 0 | 20 → 20 | 6 → 6 | Flags set for certain models, and the list that a restore copies. |
| chr/chr_model.c | 7 → 0 | 3 → 3 | – | State of the drawing buffers. |
| id/map_id.c | 24 → 0 | 12 → 0 | 13 → 13 | The bit fields have the same names as the flags. |
| main/mem.c | – | – | 31 → 22 | Heap switches. |
| main/sg_main.c | – | – | 22 → 1 | System switches. |
| rc/rcbgGuideBattle.c | – | 2 → 0 | – | Camera height of the guide map. |
| snd/snd_load.c | – | 2 → 2 | 18 → 10 | Effects to keep. |
| snd/snd_main.c | – | – | 17 → 15 | Mode and path. |
| sqs/sqs_rpc.c | – | 8 → 8 | 46 → 35 | Six request numbers. Requests 0x13 and 0x22 have no caller that shows their use. |
| tk/tk_math.c | – | – | 51 → 16 | Angles, points and splines. |
| yi/yiMap.c | – | 3 → 3 | 28 → 11 | Files of a map and animation parameters. |
| Total | 179 → 0 | 96 → 82 | 466 → 217 | |

Each name follows from the code that sets and reads the bit. One flag,
`CHR_FLAG_STAND_MOTION`, is set but never read. The compiler treats the flag
word as signed in some places and unsigned in others, so the casts stay.

## Batch 10 · Battle, equipment and visibility flags

From `6f84b12af8`, 25 files. The first number counts places that now use a
flag name of this batch in place of a number.

| File under src/game | Bare flag numbers | One-letter parameters | Finding or constraint |
|---|---:|---:|---|
| battle/ms_battle.c | – | 19 → 1 | Scene, field and group parameters. |
| battle/ms_battle_loop.c | 1 → 0 | 22 → 18 | Actor fixed during its command. |
| battle/ms_chr_init.c | 1 → 0 | 4 → 4 | Hidden equipment. |
| battle/ms_chr_stat.c | 32 → 0 | 5 → 5 | Special flags of a monster in the script interface. |
| battle/ms_command.c | 3 → 0 | 6 → 6 | Actor flags. |
| battle/ms_damage_apply.c | 5 → 0 | 21 → 21 | Actor flags and the death bit. |
| battle/ms_damage_calc.c | 51 → 0 | 44 → 35 | Physical and magical attacks, immunities, damage parameters. |
| battle/ms_damage_info.c | 1 → 0 | 3 → 3 | Zanmato immunity. |
| battle/ms_effect.c | 1 → 0 | 10 → 10 | Actor flags. |
| battle/ms_effect_common.c | 1 → 0 | 8 → 8 | Healing bit. |
| battle/ms_limit.c | – | 16 → 14 | Actor and mode. |
| battle/ms_menu.c | 1 → 0 | 12 → 12 | Sensor immunity. |
| battle/ms_motion_event.c | 9 → 0 | 10 → 10 | Hidden and story equipment. |
| battle/ms_native_motion.c | 1 → 0 | 13 → 13 | Actor flags. |
| chr/ch_calc.c | 3 → 0 | 10 → 10 | Hide masks. |
| chr/ch_draw.c | 4 → 0 | 9 → 9 | Hide masks. |
| chr/ch_func_model.c | – | 16 → 0 | Setter values. |
| chr/ch_func_motion.c | 4 → 0 | 16 → 10 | Who hides a character. |
| chr/ch_physics.c | – | 27 → 10 | Cloth rods and switches. |
| id/map_id.c | – | 13 → 8 | Triangle attribute and push radius. |
| menu/tk/tk_kaizou.c | 6 → 0 | – | Equipment that cannot be customized. |
| menu/tk/tk_mn2.c | 8 → 0 | 3 → 3 | Equipment lists. |
| menu/tk/tk_result.c | 6 → 0 | – | Equipment without a price. |
| menu/tk/tk_wshop.c | 6 → 0 | – | Equipment without a price. |
| rc/bg/rcbgGuide.c | 7 → 0 | 35 → 17 | Visibility and model flags, setter values. |
| Total | 151 → 0 | 322 → 227 | |

Scripts set the flags of a battle actor, and the scripts use more bits than
the code here reads. `enum BtlChrFlag` lists only the bits with a known effect.
The guide map has a setter for bit 3 of its flags, but that file never reads
the bit, so it has no name.

## Overlay batch 1 · Shared effect code

From `dbdb0086a2`, 156 files. The count is of fields named after their offset.

| Directory under overlays | Files | Offset field uses | Finding or constraint |
|---|---:|---:|---|
| group11/09114_ixion_summon | 3 | 32 → 7 | Names of the shared transform and emitter fields. |
| group11/09190_holy | 1 | 18 → 17 | Names of the shared transform and emitter fields. |
| group11/09196_anima_summon | 3 | 4 → 0 | Names of the shared transform and emitter fields. |
| group11/09199_thors_hammer | 6 | 46 → 21 | Shot values of the camera, emitter. |
| group11/09203_ixion_dismiss | 1 | 1 → 0 | Names of the shared transform and emitter fields. |
| group11/09208_thors_hammer | 2 | 36 → 1 | Shot values of the camera. |
| group11/09230_blast_punch | 4 | 28 → 9 | Names of the shared transform and emitter fields. |
| group11/09245_heave | 1 | 1 → 0 | Names of the shared transform and emitter fields. |
| group11/09246_tail | 1 | 1 → 0 | Names of the shared transform and emitter fields. |
| group11/09247_meteor | 5 | 62 → 0 | Rock on its way to the ground. |
| group11/09311_sinspawn_echuilles_death | 1 | 68 → 7 | Refraction mesh with the packet macros. |
| group11/09335_red_distortion_ring | 1 | 15 → 0 | Resident script types. |
| group11/09341 | 3 | 34 → 20 | Names of the shared transform and emitter fields. |
| group11/09354_anima_dismiss | 1 | 1 → 0 | Names of the shared transform and emitter fields. |
| group11/09361_cross_cleave | 1 | 2 → 1 | Names of the shared transform and emitter fields. |
| group11/09431_total_annihilation | 15 | 68 → 45 | Shake, emitters. |
| group11/09432_drifting_sparks | 2 | 1 → 0 | Names of the shared transform and emitter fields. |
| group11/09468_sunburst | 1 | 1 → 0 | Names of the shared transform and emitter fields. |
| group11/09470_vitality | 1 | 7 → 5 | Names of the shared transform and emitter fields. |
| group11/09526_jecht_beam | 2 | 25 → 0 | Names of the shared transform and emitter fields. |
| group11/09556_razzia | 5 | 31 → 2 | Names of the shared transform and emitter fields. |
| group11/09558_passado | 4 | 6 → 2 | Names of the shared transform and emitter fields. |
| group11/09614_enemy_ixion_summon | 2 | 18 → 1 | Names of the shared transform and emitter fields. |
| group11/09621_ultimate_jecht_shot | 6 | 8 → 0 | Names of the shared transform and emitter fields. |
| group11/09622_power_wave | 1 | 3 → 1 | Names of the shared transform and emitter fields. |
| group11/09629_draw_sword | 1 | 4 → 1 | Names of the shared transform and emitter fields. |
| group11/09641_ixion_summon_short | 1 | 4 → 0 | Names of the shared transform and emitter fields. |
| group11/09653_thors_hammer_short | 2 | 2 → 1 | Names of the shared transform and emitter fields. |
| group11/09657_thors_hammer_underwater | 2 | 2 → 1 | Names of the shared transform and emitter fields. |
| group11/09689_seymour_omnis_death | 2 | 2 → 0 | Names of the shared transform and emitter fields. |
| group11/09693_power_wave | 3 | 12 → 1 | Names of the shared transform and emitter fields. |
| shared/draw | 17 | 113 → 17 | Screen copy packet as a shared set of macros; edges, dome, orbit particles, faded triangles. |
| shared/ego/camera | 4 | 37 → 0 | Shake with its start and range. |
| shared/ego/character | 7 | 84 → 1 | `EgoChrFlag` and the fields of the character controller. |
| shared/ego/draw | 1 | 2 → 1 | Names of the shared transform and emitter fields. |
| shared/ego/math | 9 | 77 → 2 | Names of the shared transform and emitter fields. |
| shared/ego/particle | 6 | 33 → 0 | One emitter type in place of three. |
| shared/ego/sound | 1 | 4 → 3 | Names of the shared transform and emitter fields. |
| shared/math | 1 | 6 → 0 | Names of the shared transform and emitter fields. |
| shared/script | 11 | 46 → 0 | The private copies of the script types are gone. |
| Other directories | 15 | – | Follow the renamed declarations. |
| Total | 156 | 955 → 177 | |

The effect library had three private copies of the types of a script thread and
its slot. In one of them the parameter vector was called the position and the
position was called the rotation. The code now uses `ScriptThread`, `ScriptSub`
and `OpusPool` from the resident headers.

Two places keep a cast, marked `DEBT(CAST)`, and the dome renderer keeps local
views of the types: ee-gcc 2.9 puts an access through a union member in alias
set 0, which changes the order of the loads and stores around it.

## Overlay batch 2 · One name per object

From `cc492be837`, 401 files. The count is of fields named after their offset.

| Directory under overlays | Files | Offset field uses | Finding or constraint |
|---|---:|---:|---|
| families/elemental_spells | 1 | 19 → 0 | Particle, scale, position and transform of a strike. |
| group11/09194_energy_ray | 10 | 55 → 2 | One `EgoCamera` type with its two target modes; `EgoLookAng` from the shared header. |
| group11/09217_breath_emitter | 2 | 19 → 0 | The strand parameters are the `KeThCfg` of the resident trail code. |
| group11/09249_descending_angel | 5 | 29 → 0 | One type for the work memory, in place of three partial ones. |
| group11/09313_gatling_gun | 1 | 10 → 10 | Ejected shells and the sequence of hits. |
| group11/09317_double_reaper | 4 | 30 → 2 | Frames of the blur: in, hold, out. |
| group11/09431_total_annihilation | 5 | 54 → 1 | Matrix and mesh nodes with the shared types. The value at 0x150 of the matrix is a blend factor, not a roll angle. |
| Other directories | 373 | 125 → 108 | Symbol names and template parameters, see below. |
| Total | 401 | 341 → 123 | |

The same object often had a name in one source file of an effect and its address
in another. The manifests give the address of every symbol, so equal addresses
in one container prove that two symbols are one object. The unnamed one now has
the name of the other: 3912 unnamed pairs of container and address became 1600.
One symbol in `cloud_path.c` keeps its old assembler name, because ee-gcc hashes
the name and another one changes the register allocation.

Function templates (`*.inc.c`) took their symbols through numbered parameters,
`SHARED_S1` and so on. Nearly all users passed the same objects. The templates
now name these objects directly, and the few parameters that differ have a name:
1139 definitions became 127.

## Overlay batch 3 · Shared types and scene symbols

From `7f1ca25f95`, 348 files. The count is of fields named after their offset.

| Directory under overlays | Files | Offset field uses | Finding or constraint |
|---|---:|---:|---|
| families/death_magic | 3 | 16 → 0 | One type for the targets of the reaper, in place of two partial ones. |
| group11/09086 | 8 | 1 → 1 | Matrices and camera state of the scene. |
| group11/09114_ixion_summon | 9 | 20 → 9 | The roots, the particle heap and the vectors of the scene. |
| group11/09194_energy_ray | 10 | 0 → 0 | The globals have their real types; about 40 casts are gone. |
| group11/09199_thors_hammer | 4 | 15 → 2 | Fall of the targets: speed, bounces, spin and gravity. |
| group11/09208_thors_hammer | 5 | 15 → 0 | As 09199. |
| group11/09222_seed_cannon | 2 | 13 → 0 | Solution of the throw. |
| group11/09230_blast_punch | 5 | 20 → 9 | One type for the flight of the fist, in place of three. |
| group11/09245_heave | 2 | 17 → 0 | Speed, height of the impact and turn of the thrown target. |
| group11/09306_geosgaeno_swallow | 5 | 27 → 1 | `EgoMoveVec` and `EgoSpinAng` from shared headers. |
| group11/09307_geosgaeno_regurgitate | 2 | 2 → 0 | As 09306. |
| group11/09319_voodoo | 2 | 12 → 9 | The clone is an entry of the common target set. |
| group11/09437_blitz_ace | 2 | 4 → 0 | The ball and the partner are entries of the common target set. |
| group11/09558_passado | 9 | 15 → 0 | Fog edge, palette and TEX0 of the character overlay. |
| group11/09622_power_wave | 1 | 10 → 0 | As 09558. |
| shared/ego/draw | 4 | 20 → 0 | As 09558. |
| shared/ego/math | 4 | 0 → 0 | New headers for the moving vector and the spinning angle. |
| shared/script | 12 | 46 → 2 | The runtime uses `OpusPool` and `HwRegs2008250` of the main program. |
| Other directories | 259 | 78 → 46 | Symbol names and template parameters, see below. |
| Total | 348 | 331 → 79 | |

The manifests had 9228 entries for symbols that no source uses any more, most of
them left from the old target list code. They are gone. Of the 295 unnamed pairs
of container and address that were left, 116 more have a name now.

Several scenes had a private view of `g_targets`; they now use `P7Targets` from
`shared/target/target_set.h`. In the same way the Opus runtime of the overlays
had a private view of the pool and of the test controls.

Three copies of the character overlay called the palette fields blend
parameters. The copy in 09341 shows what they are: its scene passes an entry of
the palette table of the effect file.

Templates named their parameters after the address of the first copy, such as
`OVL_9130_F1`. The parameters that were the same everywhere are gone, the others
say what they change. The Opus runtime took about 30 symbols as parameters; now it has
three switches. `EgoGoTgt_init` keeps its nested blocks, because the order of the
loads depends on them.

## Overlay batch 4 · Draw requests and homing paths

From `671d09106f`, 120 files. The count is of fields named after their offset.

| Directory under overlays | Files | Offset field uses | Finding or constraint |
|---|---:|---:|---|
| group11/09114_ixion_summon | 2 | 7 → 1 | The target of the arc is an `EgoThTgt`. |
| group11/09138_thundaga | 3 | 7 → 0 | One work type for both files; each of the three parts has a position, a scale and a matrix. |
| group11/09139_thundaga_underwater | 1 | 3 → 0 | As 09138. |
| group11/09199_thors_hammer | 6 | 18 → 0 | Radius, gain and arrival radius of the homing arcs. |
| group11/09206_shiva_summon | 1 | 5 → 0 | The two props are entries of the common target set. |
| group11/09230_blast_punch | 4 | 15 → 0 | One `EgoSpinVec` for three files; `EgoLookAng` from the shared header. |
| group11/09290_toxic_spray | 1 | 5 → 0 | The spray is a common `P8PObj`. |
| group11/09313_gatling_gun | 1 | 10 → 0 | Fields of the draw request. |
| group11/09341 | 3 | 20 → 0 | Colour, scale and fog heights of the draw context. |
| group11/09382_curse | 1 | 3 → 0 | What the two vectors of a droplet are is not known, only that their difference is its place. |
| group11/09393_hellbiter | 3 | 8 → 0 | Rotation of the caster; delay, target and head of a bite. |
| group11/09431_total_annihilation | 7 | 7 → 0 | Homing fields. The padding behind an emitter belongs to its type. |
| shared/draw | 13 | 24 → 0 | Draw request and the scratchpad of the fading model renderers. |
| shared/ego/math | 4 | 8 → 0 | Names of the vector and matrix nodes. |
| shared/ego/particle | 12 | 0 → 0 | `EgoThTgt` and `EgoThCst` have no second copy any more. |
| Other directories | 58 | 121 → 7 | Symbol names and template parameters, see below. |
| Total | 120 | 261 → 8 | |

The draw request had a field `drawId`. It is not an identifier: the renderer
puts its two bytes into the GS register ALPHA, as the blend mode and the fixed
alpha value, and 0 means the mode of the model. It is `alphaBlend` now, in the
main program too, and `alphaMode` and `alphaFix` where the code writes the bytes
one at a time.

`LinkedEffectNode` and `ParticleNode` were second copies of `EgoThTgt` and
`EgoThCst`, the target and the emitter of homing paths. Three floats without a
name in the one are the homing radius, the homing gain and the arrival radius of
the other. One store in 09114 keeps a cast, marked `DEBT(CAST)`: with the shared
type the compiler puts it in another place.

The model renderers with a fade took untyped arguments. They are the Opus slot,
the bounds of the model, the state of a breaking model and a texture.

A bit in `EgoChrPos` selects the centre of a character instead of the place it
stands on. About 120 of the uses that the count still shows are not fields of
this kind, but packet words such as `ui32` and `ul64`.


## Overlay batch 5 · Pause flag, sounds and the rest

From `4fe200e416`, 114 files. The count is of fields named after their offset.

| Directory under overlays | Files | Offset field uses | Finding or constraint |
|---|---:|---:|---|
| group11/09194_energy_ray | 4 | 6 → 0 | The scene vectors are `EgoVec`. |
| group11/09199_thors_hammer | 5 | 5 → 0 | Context of the target group. |
| group11/09306_geosgaeno_swallow | 1 | 1 → 0 | Angle of the throw. |
| group11/09317_double_reaper | 3 | 5 → 0 | The sound of a hit is divided by the number of targets. |
| group11/09393_hellbiter | 1 | 0 → 0 | The three heads are handles of the target set. |
| shared/draw | 2 | 0 → 0 | Frames before a zoom blur starts. |
| shared/ego/math | 3 | 1 → 0 | `EgoLookAng_visit` with the shared types. |
| shared/ego/node | 4 | 3 → 0 | The pause flag of a node. |
| shared/ego/sound | 2 | 4 → 0 | Volume scale and pan. |
| Other directories | 89 | 87 → 1 | Mostly the pause flag of the scene root. |
| Total | 114 | 112 → 1 | |

The byte at 0x1B of an Ego node, which every scene sets in its root, is the pause
flag: `EgoCtrl_visit` leaves out a node that has it while the game is paused.

`EgoSe` had a field `vol`. The main program takes it as the pan of a sound without
a place, with 64 in the middle. The volume is the other field, a scale with 256
for the volume of the cue.

The configuration of a homing path is `KeThCfg` of the main program. Its field at
0x20 is the length of a step, so `samplePeriod` and `sampleTime` were wrong: the
trackers of Thor's Hammer move by a distance, now `stepLength` and `distance`.

What remains is there on purpose. Most of the counted uses are packet words such
as `ui32`. The other fields are only set, nearly all to 0, in the code read for
this batch, so nothing shows what they mean. About 70 empty functions keep their
address for the same reason.

## Last names · Arguments, offsets and addresses

From `7e157023ca`, the resident program and all overlays. The counts leave out
comments, but include a few registers and packet words.

| Tree | Offset field uses | Symbols named by address | Parameters named by number |
|---|---:|---:|---:|
| src and include | 398 → 197 | 292 → 185 | 114 → 85 |
| overlays | 60 → 59 | 225 → 204 | 1,814 → 43 |

Reading the users corrected some older names. `RcModelPartHdr.flags` is a texture
number. Three fields of the VIF state in `platform/devvu1_state.c` had the names of
other registers. `EgoThTgt_clear_active` works on a blur, now `EgdBlur2_hide`, and
the arguments of `op_oef2_se_on` are a pan and a volume scale.

Some names have weaker evidence. `SndClearWave`, `TOEscapeMenu`,
`TOBtlSearchFreeAnmBuff`, `_TOBtlDrawStdCursor` and `_TOBtlNothing` follow from the
order of the functions between known neighbours, since their bodies are empty or
return a constant. `opd_heap_display_init` follows from its place and callers.

What stays:

* **Fields.** Most are only set, or copied from a file and never read. The two
  words of `ShapeDrawParams` at 0x00 and 0x18 are always 0, and `op_shape_draw`
  does not read them.
* **Functions.** Most are empty or return a constant. `func_002EA328` is `exit` of
  libgcc. The compiler treats that name as a builtin, so it keeps its address.
* **Parameters.** What is left in `src` is mostly newlib code.
