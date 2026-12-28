# Resident source names

The [name map](../config/source_names.tsv) covers all 342 address-named
C files at `3a317059f`. All 342 have been renamed. The first 24 belong to
[the Tk menu](../src/game/menu/tk). Of the remaining 318, 22 also changed
directories. No build unit was split or merged. The map excludes newlib,
IOP and overlays. The shared LZ header moved with its callers.

## Find a file

Run `python3 -B tools/source_names.py 0x23cbd0` from the repository root.
The first line is the current path. The command also accepts a former
path, either filename or a bare stem such as `tk_save`. The [PAL unit list](../config/units.txt)
retains the start and end addresses. The first block of each unit in the
[code map](codemap.svg) shows its source path on hover.

## How to read the map

Each row gives the old and current paths, the basis for the name,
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

## Source name inventory

The ten verified discs contain nine distinct resident EE executables.
The European demo and beta share one executable. Counting each source
filename once across all releases gives **60 names**. The tree already
used 41 of them before the renames. The 14 `original` rows in the
[name map](../config/source_names.tsv) bring that number to 55.
The five other names identify code inside differently named files.

Every release contains the same 41 PAL `.c` names and `moviefunc.ac`
(PAL `0x56b5c0`). The other 18 names occur in the following releases.

* Only the US Official PlayStation Magazine demo (`opm`) contains
  `ch_tim.c`, `ch_seq.c`, `ch_calc.c`, `ch_draw.c`, `ch_func.c`,
  `ch_anim.c`, `ch_data.c`, `ch_physics.c`, `ch_texture.c` and
  `chevent.ac` under `src/chr/`, along with `sggs.c`, `sugi.c` and
  `util.c` under `src/main/` and `src/id/map_id.c`.
* Japan (`jp`), the European demo and beta, the September US alpha
  (`sep28`) and `opm` contain both `albhed.c` and `mes.c`.
* The European demo and beta and `sep28` contain `tkmenuctrl.c`.
* Only `sep28` contains `tkdbg.c`.

| EE release | .c | .ac | Total |
|---|---:|---:|---:|
| Each of pal, usa, oct26, jp-intl, intl | 41 | 1 | 42 |
| jp | 43 | 1 | 44 |
| Each of eudemo, eubeta | 44 | 1 | 45 |
| sep28 | 45 | 1 | 46 |
| opm | 56 | 2 | 58 |
| Distinct across all ten discs | 58 | 2 | 60 |

## What the release strings establish

The addresses below are EE virtual addresses in the named release. To
repeat a check, resolve the symbol in the [release layout](../config/targets),
read the string at its offset from the retail `.rodata` base and check the
file and line arguments at the call site. The map includes the OPM
addresses for the nine `src/chr` C names and `src/id/map_id.c`.
The other regional diagnostics can be reproduced at the following addresses.

| Source | jp | eudemo and eubeta | sep28 | opm |
|---|---|---|---|---|
| albhed.c | 0x543750 | 0x54e210 | 0x55c290 | 0x55adc0 |
| mes.c | 0x543948 | 0x54e408 | 0x55c488 | 0x55afb8 |
| tkmenuctrl.c | — | 0x5519d0 | 0x55fa50 | — |
| tkdbg.c | — | — | 0x563798 | — |

`TOLoadAlbhedTable` records line 132 in Japan and 43 in the other
four releases with this allocation. `MacroDic_Load` records line 2218
in Japan, 2243 in the European previews, 2259 in September and 2245 in
the magazine demo. `TkMenuMainAllocWindow` reports line 1630 on
allocation failure. `TkEnableDebugFont` allocates its buffer at line 29.

* OPM points to `ch_calc.c` in the character calculations, in the existing
  `ch_neck.c` checks at lines 1522–1566 and in the following `Ch_Check`
  at line 1801. By `Ch_ShadowSetHeight` the diagnostics cite `ch_draw.c`.
  The same string at `0x552e48` continues through the texture checks at
  lines 1280–1301 and the point-light allocation at 1391. The
  `ch_draw_tex.c` and `ch_draw_light.c` reflect that continuation.
* Three units at `0x110158`, `0x1106a8` and `0x110910` share OPM's
  `ch_func.c` at `0x5533c0`. Their checks progress through lines 9–259,
  276–429 and 434–640. The continuation names are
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
  player's `moviefunc.ac` is evidence for the stem of the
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
  files `sa_menu_cmd1.c` through `sa_menu_cmd5.c` follow link order. Each
  starts with the command range and any gaps. The remaining predicates
  for 0x3113 through 0x311e are in `sa_menu_monster.c`.
  The `tk_atel` pair shares table 1 and the `yiAtel` group shares table 8.
* The `sa_lz` pair shares decoder code across an alignment change. The
  four adjacent particle random-key files vary the component widths.
  The two battle guide hooks follow `rcbgGuide.c` and share its height
  limit. These relationships suggest common sources with uncertain cuts.

### Directory decisions

* OPM supplies `src/id/map_id.c`. Its `ch_draw.c` diagnostics also extend
  through the point light allocator, so `ch_draw_light.c` belongs in `chr`.
* `sg_symbols.c` and `sg_dump.c` join the `main` diagnostics. The former
  resolves host ELF symbols for assertion reports. The latter prints
  matrices and memory through the same debug output.
* The three `atel_cmd_*` files for screen, scene and lighting commands
  implement native table 4 and pop arguments from the event VM stack.
* All ten `sa_menu*` units in `sa` share condition, setter and action
  tables for the Help and HDD screens. The two `sa_lz*` units implement
  the two compression methods used by both audio and disc readers.
  Their private header stays beside them.
* In [nkz_balance_stats.c](../src/game/abm/nkz_balance_stats.c), the ten
  balance functions occupy 928 bytes and the four particle callbacks
  occupy 256 bytes. The summon menu's `g_TkMenuSummonGrowStats` table
  joins the eight material cost functions to the HP and MP formulas
  in `nkz_balance.c`. The mixed unit stays together in `abm`.
* `tk_msg_speed.c` and `tk_vibrate.c` own state used beyond event scripts.
  Text scrolling reads the language factors. Effect code also starts
  vibration, which combines eight requests into two motor strengths.

## Reproduction

The [link order](../config/units.txt) supplies the PAL boundaries.
`python3 -B tools/mk_units.py` restores the paths from the name map by
PAL start and checks the [directory exceptions](../config/modules.tsv).
`python3 -B tools/relayout.py` also refreshes the splat segment list and
the `source:` tags in the historical [TU study](TU.md). Both commands
accept `--check` for a read-only comparison. Run `python3 -B tools/codemap.py`
to refresh the SVG and `python3 -B -m unittest tests.test_source_names`
to verify the paths and evidence.

The [boundary finder](../tools/find_tus.py) adds the same tags after
inference. It estimates 369 groups with current symbols. The historical
study records 375. Both cover 341 renamed units. The graphics stub at
`0x1000c8` precedes the study's start at `0x100108`. All 342 appear
in the link order and on the code map.

Case-insensitive stem checks cover resident, assembly, overlay, IOP and
VU sources. The stems `ee_sifrpc`, `ee_fileio` and `ee_loadfile` avoid
collisions with IOP objects. Four generated function listings have the same
case-folded stem as their owner (`Ch_Anim`, `Sg_Main`, `Sg_Capture`
and `opu_unit`). They live inside per-unit assembly directories. No two
sources share an object path or assembly directory.
