# Resident source names

The [name map](../config/source_names.tsv) covers all 342 address-named
C files in the tree at `3a317059f`. Only the 24 files in
[`src/game/menu/tk/`](../src/game/menu/tk) have been renamed. The other
318 entries are proposals. No files moved between directories, and no
unit was merged or split. The map excludes newlib, IOP and overlays.

## Find a file

Run `python3 -B tools/source_names.py 0x23cbd0` from the repository root.
The first line is the current path. The command also accepts a former
path, either filename or a bare stem such as `tk_save`. For a pending
rename it prints the existing address-based path first and labels the
proposal separately. The [PAL unit list](../config/units.txt) retains the
start and end addresses. The first block of each unit in the
[code map](codemap.svg) shows its source path on hover.

## How to read the map

Each row gives the old and proposed paths, the basis for the name,
one observation and a confidence rating. **Only `original` identifies a
developer filename.** The other names are ours.

* **original** (14) requires a filename string tied to the code that uses it.
  The name applies to the basename. A mixed build unit can contain just
  part of that file or the end of another one.
* **family** (87) follows a sibling with a known naming convention, for
  example `movie_audio.c` alongside `movie_cd.c` and `movie_str.c`.
* **descriptive** (241) names the main responsibility. The evidence comes
  from the functions, data, strings, callers or callback tables.
  For instance, [tk_save.c](../src/game/menu/tk/tk_save.c) handles both
  save and load operations, including card scanning and icon creation.

High confidence (289) means the scope is clear. Medium confidence (53)
usually indicates mixed responsibilities or uncertain boundaries.
No subject required retaining the address. The evidence here is static.
The remaining uncertainties concern the original file boundaries and
the choice of a name for code that serves several purposes.

### Menu pilot

The September preview preserves `tkmenuctrl.c` at `0x55fa50`. The two
European previews preserve it at `0x5519d0`. Match
`g_TkTraceMenuCtrlFile` in the [September layout](../config/targets/sep28.json)
to the failed allocation diagnostic in
[TkMenuMainAllocWindow](../src/game/menu/tk/tkmenuctrl.c), which reports line
1630. This ties the string to the controller. The other 23 names in the
pilot are descriptive.

The controller handles the frame loop and window pool. The main party
screen lives in [tk_main.c](../src/game/menu/tk/tk_main.c).
[tk_shop.c](../src/game/menu/tk/tk_shop.c) contains the price panels used
by both shops and some gear and stat helpers. The item and weapon shop
controllers live in `tk_ishop.c` and `tk_wshop.c`.
[tk_roundbox.c](../src/game/menu/tk/tk_roundbox.c) spends most of its
code on a semicircle table and curved GS packets. It ends with a few
short menu state accessors. Those two mixed units have medium confidence.

## What the release strings establish

The addresses below are EE virtual addresses in the named release. To
repeat a check, resolve the symbol in the [release layout](../config/targets),
read the string at its offset from the retail `.rodata` base and check the
file and line arguments at the call site. The map includes the OPM
addresses for the nine `src/chr` names and `src/id/map_id.c`.

* OPM points to `ch_calc.c` in the character calculations, in the existing
  `ch_neck.c` checks at lines 1522–1566 and in the following `Ch_Check`
  at line 1801. By `Ch_ShadowSetHeight` the diagnostics cite `ch_draw.c`.
  The same string at `0x552e48` continues through the texture checks at
  lines 1280–1301 and the point-light allocation at 1391. The proposed
  `ch_draw_tex.c` and `ch_draw_light.c` reflect that continuation.
* Three units at `0x110158`, `0x1106a8` and `0x110910` share OPM's
  `ch_func.c` at `0x5533c0`. Their checks progress through lines 9–259,
  276–429 and 434–640. The proposed continuation names are
  `ch_func_motion.c` and `ch_func_model.c`.
* The [character event checks](../include/ffx/chr_event_assert.h) cite
  `src/chr/chevent.ac` at OPM `0x556668`. Six successive sets of line
  numbers run from 66 to 1817. The motion group loader between lines
  1396 and 1492 uses the related debug messages. The `chevent_*` names
  identify parts of this run, including the player commands before table 5.
* The OPM debug drawing allocator records `src/main/sggs.c` at
  `0x5548f0`. The test at the end of the unit records `src/main/sugi.c`
  at `0x554950`. The neighboring GS packet helpers finish in the drawing
  unit. OPM also preserves the exact name `src/main/util.c` at
  `0x554b78` for both host reads and capture allocations.
* The Japanese dictionary allocator cites `mes.c` at `0x543948`.
  The earlier Al Bhed loader cites `albhed.c` at `0x543750`. Together
  they show why an inferred unit can span different original sources.
  In contrast, the end of `tu_231` and the existing `meswin.c` in
  `tu_232` both cite `meswin.c` at `0x543f98`, lines 2302 and 2453.
* September's `tkdbg.c` at `0x563798` identifies the debug font allocation
  at line 29 in a unit also handling sound errors and host logging.
  The name applies only to the preview-specific portion. The movie
  player's `moviefunc.ac` is evidence for the stem of the proposed
  `moviefunc.c`. The changed extension is our choice.

## Groups to keep together

The [split list](../config/unit_splits.tsv) and [compiler flags](../config/cflags.txt)
describe how the matching build divides the code. These related names
keep the separate link inputs visible.

* `tu_000` already separates `chr_model.c` from `chr.c` for regional linking.
  `tu_008` includes the neck code described above. In `tu_041`, the
  `sg_vtex_set`, `sg_vtex_get` and `sg_vtex` parts share position and
  normal tables. The middle part has different alignment and scheduling.
* `tu_106` ends in `tex_anim_channel` with a different assembler.
  In `tu_127`, `yiDebugText` starts with a 256-byte-aligned font and
  moves independently of `yiDebugDump` in other releases.
* `tu_215` has three `ms_native_action` parts. The 16-byte `_time` part
  converts a camera frame count for command 0x70f0 with the delay-slot
  assembler. The `_effect` part resumes the ordinary flags.
* The `mes_draw`, `mes_time` and `mes` parts of `tu_227` isolate the
  message timing code. In `tu_231` only `meswin_lang` requires the aliasing
  exception between `meswin_main` and `meswin_tex`.
* `tu_318` pairs `opu_vector` with `opu_vector_chr`. The three
  `opp_anim` parts in `tu_323` share one script table with a different
  loop alignment for the middle part. In `tu_327`, `op_ot_flash` changes
  assembler after the ordering table setup in `op_ot`.
* `tu_349` and `tu_350` divide the `devvu0` and `devvu1` controls by
  assembler requirements. The shared `devvu_mem` routines use VU0 memory
  to transfer VU1 state. In `tu_369` the `tty_patch` and `tty_thread`
  parts use typed kernel calls between `tty.c` and `tty_io`.

### Likely shared sources

* The `atel_cmd` handlers of table 0 and the `atel_debug` handlers of
  table 12 cross several estimated cuts. The `atel_script_entry` and
  `atel_script` accessors read adjacent script fields in the same direct
  and by-ID forms. The camera commands split look-at and shake setters
  from their resets. The `ms_native` group shares table 7 and divides
  related effect waits between its final two units.
* The `sa_menu` callbacks populate the same help tables. One cut divides
  the name getters within one character's equipment abilities. The five
  command filenames use game command IDs, with gaps documented in the map.
  The `tk_atel` pair shares table 1 and the `yiAtel` group shares table 8.
* The `sa_lz` pair shares decoder code across an alignment change. The
  four adjacent particle random-key files vary the component widths.
  The two battle guide hooks follow `rcbgGuide.c` and share its height
  limit. These relationships suggest common sources with uncertain cuts.

### Directory decisions

No directory moves are proposed. OPM gives a historical `src/id` path
for the map ID routines, currently alongside the character code. The
table 4 and 5 handlers cross `chr` and `main`. The NKZ formulas cross
the Sphere Grid and particle directories, with aeon HP and MP gains in
`nkz_balance` and the other eight stats before the particle callbacks in
`nkz_balance_stats`. Moving a whole mixed unit would also move unrelated code.

## Reproduction

Run `python3 -B -m unittest tests.test_source_names` and
`python3 -B tools/codemap.py`. The [build list](../config/units.txt)
owns the live paths. The [boundary finder](../tools/find_tus.py)
adds overlapping source names to the evidence column after inference.
A fresh run with the current symbols found 369 groups. The historical
[study](TU.md) has 375. Four menu starts fall inside fresh groups, so
the annotations use intersecting address ranges. Both maps retain all
24 paths without changing any inferred cuts.

Case-insensitive stem checks cover resident, assembly, overlay, IOP and
VU sources. The proposed `ee_sifrpc`, `ee_fileio` and `ee_loadfile` avoid
collisions with IOP objects. Four generated function listings have the same
case-folded stem as their proposed owner (`Ch_Anim`, `Sg_Main`, `Sg_Capture`
and `opu_unit`). They live inside per-unit assembly directories. No two
sources share an object path or assembly directory.
