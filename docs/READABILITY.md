# Readability pilot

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
