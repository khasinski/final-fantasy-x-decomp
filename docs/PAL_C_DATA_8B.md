# PAL initialized data after the Opus pilot

Steps 1–3 add **83 C objects in 50 owner files** relative to
[`73e82f2c4`](PAL_C_DATA.md). The [inventory](pal_c_data.tsv) lists each
owner under `src/` without its `.c` extension, the address, byte count,
pointer count, nonzero bytes and regional coverage. The 85 rows at this
stage included the two Opus pilot objects. [Stage 8c](PAL_C_DATA_8C.md)
expanded the list to 601. Two more files, `ppp_2856F0.c` and
`particle_26CCE0.c`, supply structure tags for callback declarations.

## What changed in the packed section

Of 2,525,596 bytes, 2,057,785 are zero. Counting whole spans between
catalogue names gives 769 entirely zero spans out of 1,202, covering
1,762,868 bytes (69.8%). A mixed span often contains many zero bytes.
The [source report](REPORTING.md#initialized-data-and-fixed-addresses)
also splits spans at object and input boundaries.

Typed C grew from 2,968 to **51,828 bytes**, including 1,896 from newlib
and 1,072 from the pilot. Its nonzero bytes grew from 1,222 to 12,771.
The unclassified split shrank from 1,979,620 to 1,930,752 bytes. It now
holds 1,835,524 zero bytes and **95,228 nonzero bytes**. The four measured
assets still occupy 543,008 bytes. Other assets may remain unclassified.

Eight former split bytes now come from linker alignment at `0x30b2d6`
(2), `0x31fb8d` (3) and `0x32370d` (3). They earn no C credit.
The separate 100-byte tail of the link map lies outside the packed section.

### New objects only

* **27 pointer arrays** occupy 2,876 bytes, including 2,002 nonzero
  bytes and 672 relocations. This includes single-word callback unions.
* **41 structures or arrays with pointers** occupy 43,136 bytes,
  including 8,169 nonzero bytes and 2,711 relocations.
* **15 structure arrays or records without pointers** occupy 2,848
  bytes, including 1,378 nonzero bytes.
* **Standalone scalars and zero buffers** each account for zero objects
  and zero bytes. There are 37,311 zero bytes inside the new objects,
  including null pointers and eleven four-byte menu state fields that
  appear as separate zero spans.

This gives **48,860 bytes**, of which **11,549 are nonzero**. The
3,383 `R_MIPS_32` sites occupy 13,532 of those 48,860 bytes. The counts
exclude linker aliases. Each object contributes to just one category.

## Pointer and callback tables

At `e94c48a28`, 45 files supplied 65 objects, 29,052 bytes, 7,723
nonzero bytes and 2,557 relocations. All initializers were written by
hand. The report tool reads compiled metadata and emits counts.

* The populated Atel groups 0, 1, 4–9 and 11–13 have 1,499 records
  (23,984 bytes, 1,601 callback sites). Group 0 includes
  `Native_01eb_VibrateSetStreamCommon` at slot `0x1eb`. The dispatcher
  owns the eight fallback records. Group 6, 7 and 9 definitions live
  with their battle handlers.
* Seven Sa tables contribute 2,124 bytes and 487 relocations. Menu
  work includes 21 `V5Proc` records, the 11 configuration items and
  four row lists, window callbacks and message callbacks. The sphere
  grid directories reference existing texture, shape and node symbols.
* All three pilot follow-ups landed. `op_2B1720.c` owns 128 bytes,
  `opp_2AC750.c` owns two disjoint ranges of 76 and 104 bytes, and
  `tk_22CE70.c` owns 280 bytes of summon stat records in addition to
  its menu procedure.

## Structure arrays

The next 18 objects added 19,808 bytes, 3,826 nonzero bytes and 826
relocations. The most useful boundary evidence came from the 40-byte
`T6_PrOps` stride used by `_pppInitPdt`.

* `ppp_268680.c` owns 145 records at `[0x36f210, 0x3708b8)` with
  314 callbacks. The last row uses `KeLnsStretchOt`. A 146th row,
  as previously suggested in the catalogue, would consume the display
  flag and neighbouring state.
* `ppp_291120.c` owns 247 records at `[0x370918, 0x372fb0)` with
  448 callbacks. Row 246 uses `pppEmptyProg4_Step` and
  `pppEmptyProg4_Con`. The following 68 bytes start with
  `0x28201c14` and `0x30282018` and stay separate.
* `ei_258140.c` owns 32 records at `[0x3271c0, 0x3276c0)` with
  64 callbacks in sphere grid order.

The remaining objects cover 139 capture records, two field particle
lists (maps 97 and 565), battle status, effect and number frame records,
seven grid link palettes, message margins, status stats, name entry
limits and cursors. The number frame array preserves 32 triples even
though the observed code uses only the first 30.

## Placement and verification

Each `PAL_DATA` definition selects a separate EE input section.
[`config/c_data.tsv`](../config/c_data.tsv) records its original address
and exact size. The linker checks the end before setting the next address.
Increasing the pilot size by four bytes failed the assertion even with
padding available. The split skips those inputs and preserves original
alignment in the remaining fragments. Optional `name=offset` entries
keep references such as `g_StatusTable2` and the menu link fields valid.
No global name common to the pilot and this build changed address.

`FFX_PARTIAL_EE` keeps these definitions out of the regional text pass.
The [separate data pass](REGIONAL_DATA.md) selects individual sections
for all nine images. The packer still reads other ranges from the PAL ELF.
Each column in the inventory counts PAL bytes according to their final
writer at the corresponding regional address. `L` means regional linked
input, `G` a generated table, `P` a PAL copy, `R` a relocated PAL pointer and `I` another
initializer or conversion. `M` counts a PAL byte mapped more than once,
just once. `-` means no corresponding range in the recipe. A release
can have independent data there. `Z` denotes unwritten space.

For example, all nine other releases use 2,496 linked, 6,672 copied and
712 relocated bytes for `g_pppPropOpsFull`. All link the 1,112 capture
bytes. Four use the full 528-byte configuration list (`intl`, `usa`,
`oct26`, `jp-intl`). Five map 480 of its bytes.

Some callbacks have more specific parameter types or ignore trailing
EE arguments. The casts depend on the EE ABI. Clang accepted 51 of
the 52 touched C units on each of the four host targets. The nested
functions in `ke_2803C0.c` already failed on the pilot.

To reproduce the checks with the registered local inputs, run

```sh
make shift-effects
make verify-targets
make verify-targets-hasm
make verify-targets-iop
python3 -B -m tools.pointer_audit
python3 -B -m tools.pal_data_report | diff -u docs/pal_c_data.tsv -
python3 -B -m unittest discover -s tests -p test_pal_c_data.py -v
```

The placement tests check the map, aliases, raw bytes and every
relocation site against the independent PAL pointer list. They then
reconstruct the expected bytes for each shifted range using the
displacement of each pointer's target. In both groups, the control
and all three packed growth variants (`0x100`, `0x140`, `0x2000`) matched
the corresponding pilot builds. Each of the 584 uncompressed effect
files also matched its pilot counterpart for every shift.

At each checkpoint all ten packed EE files matched their local
originals byte for byte and by registered SHA-256. The pointer review
file matched the pilot exactly (8,132 rows, 7,237 confirmed fixed by
cross-release comparisons). This preserves the 895 rows without that
particular evidence. The six distinct sound drivers across the ten
releases also matched at both checkpoints. All 228 tests ran successfully
across the host and Docker runs combined. Their skip sets were disjoint.

## Scope and pace

With parallel manual work and quick PAL comparisons, setup and the
pointer group took about 14 minutes. The structure group took another
seven minutes. Host compatibility checks and the EE section guard
brought the source pass to about 24 minutes. Full regional builds,
effect checks and compiler measurements overlapped this work. The
refreshed report was ready after about 48 minutes including verification.

`atel_145938.c` registers groups whose tables belong to handler files.
The large spans examined in `ms_1A56F8.c` include zero state and aliases.
Its width and height are individual scalars. `ms_1D8C28.c` uses cue
fields inside game state. `to_1FA0E8.c` references shape banks, which
remain in the split. No standalone buffers, shape banks, models,
textures or mathematical tables were converted.

Three zero spans alone account for 1,639,824 bytes. In particular,
the 65,552-byte span at `g_OpuCurrentScriptSub` exceeds the size of its
declared type. A future pass needs allocation, clear and indexing
evidence for the individual objects. Neither those spans nor the
95,228 unclassified nonzero bytes can be costed at the callback rate.
