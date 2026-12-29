# Battle effect names

The [folder map](../config/effect_names.tsv) covers 584 PAL effects and both
JP-only slots. The [source map](../config/overlay_sources.tsv) covers all 4,101
C files, headers and fragments at `304b702c4`. The current tree uses all
**4,072 changed paths**, including the 98 pilot files. The other 29 paths
already fit the layout. No unit was split or merged.

## Follow an old link

Run these commands from the repository root. They need no disc image.

```sh
python3 -m tools.effect_names 09118
python3 -m tools.effect_names ovl_09224_0c48.c
python3 -m tools.effect_names shared/script/opus/script_start.inc.c
python3 -m tools.effect_names --check
```

For example, the old Water Spurt unit at offset `0xc48` is now
[trail_and_impact.c](../overlays/group11/09224_water_spurt/trail_and_impact.c).
The [manifest](../overlays/group11/09224_water_spurt/units.json) still gives
the exact link address. Lookups accept either spelling, print the current
path and show all matches for an ambiguous basename. The older
[overlay_names.tsv](../config/overlay_names.tsv) describes function names.

## Folder decisions

`effect` is the decimal runtime number. `container` is the five-digit PAL
file index, normally 9044 plus that number. The two rows prefixed `jp_`
use Japan's base of 8800. JP 060 is file 08860. JP 777 is file 09577,
a debug copy of effect zero. PAL 09577 is a different effect.
Use the release and effect together for cross-region lookups.

* **521 PAL subjects** have supporting evidence. The [command list](BATTLE_EFFECTS.md)
  supplies 471 slots. Only 470 have meaningful names. Command 254 leaves
  09626 unresolved. The other 51 names come from 22 additional summon slots,
  24 event or battle selections, two formation variants and three byte-identical
  relatives of Energy Blast.
* **63 PAL numbers** remain bare. These include the generic command,
  44 unverified visual notes and 18 other unknown subjects. The JP-only
  scene 060 also has no confirmed subject. A visual note alone never supplies
  a folder name.
* **421** PAL folders exist. Of these, 365 have descriptive suffixes and
  56 retain only the number. There are 419 manifests. Blind Ball and Mute
  Ball each have a source folder and share the manifest in 09329.
  The map marks the initial 20 directories as `pilot` and the remaining
  folders as `directory`. The 163 PAL slots without folders and the JP
  debug copy are `virtual`. Their code is registered elsewhere.

A common subject covers spells and items that play the same effect.
Suffixes distinguish `_underwater`, `_short` and `_lang_2` or `_lang_0_3`.
One container can have several uses. For example, 09641 is both a secondary
Aerospark entry and the repeat Ixion summon. The map records both and uses
the actor-specific selector for the folder. The numbers distinguish repeated
command labels. The command text comes from the game. The folder names are ours.

## File decisions

Each row gives the current path in `new_path`, its basis, a concrete
observation, confidence, effect count, instance count and status.
`pilot` identifies the first 98 moves, `renamed` the next 3,974 and
`keep` the 29 paths that stayed the same.

* **Original** covers 21 files with 20 distinct class names found in the
  PAL images, including `EgoTask` and `EgoNode`. Each row identifies a
  container holding the name. The class name is original. The snake case,
  extension and directory are editorial choices. No original filename is implied.
* **Family** covers 70 names that follow a related implementation.
  **Descriptive** covers 4,010 names based on the code, data, callers or
  callback tables. Both are our wording. Confidence is high for 3,840
  files and medium for 261, including mixed units and most files with
  no current consumer. A name can describe the local role even when the
  story purpose remains unknown.

The inventory includes 3,138 ordinary C files, 692 headers, 262 included
C fragments and nine other includes. The [usage audit](../tools/effect_names.py)
counts each logical effect once and each release/effect pair once, across
all ten releases. It follows regional substitutions, whole and partial units,
donor imports, JP-only placements and transitive quoted includes. These are
static dependencies. Conditional includes count even when a particular
preprocessor branch is inactive.

**1,467 files** serve more than one effect. The map puts all of them under
`overlays/shared/`, including 949 ordinary C files. The directory
contains 1,503 files in total. For example,
[script_start.inc.c](../overlays/shared/script/opus/script_start.inc.c)
reaches 120 effects and [point_distance.c](../overlays/shared/math/point_distance.c)
reaches 159. Shared functions retain separate units for separate compiler
options or implementations. Keep the Opus runtime and its wrappers, the
elemental spell template and its initializers, and the four formation updates
together when reviewing related code. There is no proof of original file boundaries.

**2,400 files** serve one effect. Three moved to the folder of their sole
user. Blind Ball and Mute Ball moved from 09329 to 09330 and 09331,
respectively, and the long Zanmato slice moved from 09654 to 09478.
**234 files** have no selected use,
including 203 headers, 29 fragments and the separate draw wrappers in 09711
and 09712. They remain in the map. A zero count is insufficient evidence for deletion.

## Runtime evidence

The observations below use a local PC build with PAL inputs. They describe
execution and state changes. They do not establish PS2 field offsets, visual
appearance or original file names.

### Story play

Start a PAL game on the standard grid. Trace `MsEventEffectRead` and
`MsEventEffectStart`, recording event, map and actor when the effect
becomes active. Follow the opening highway battles, Baaj, the salvage ship,
Besaid, the Liki and Kilika. Resume at save points between segments.
The runs with silent sound and with the IOP driver reached map 149 and
agreed on all 25 distinct event/map/effect/actor combinations. Three had
command labels already. For the pilot, actor 27 selected these effects.

* Event 49, map 32 starts 09418 before the dive and the encounter.
  The [debris code](../overlays/group11/09418_baaj_platform_collapse/debris.c)
  supports the platform collapse.
* Event 63, map 34 starts 09411 just before the Klikk battle.
  [Footsteps](../overlays/group11/09411_baaj_klikk_entry/footstep.c)
  trigger the particle sequence.
* The same event starts 09523 during the encounter. Its
  [script](../overlays/group11/09523_baaj_hall_bursts/scene_init.c)
  runs four bursts at one fixed position. The trace does not identify a door.

### Controlled probes

* For actors 8 through 17, call [MsGetSummonMagicEffect](../src/game/battle/ms_command.c)
  with command `0x3100`. In mode 0, clear option bit 11 and vary the used
  flag. Repeat with bit 11 set, then check modes 1 and 2 for dismissal and
  death. Restore the flags afterwards. Both runs returned the same 50
  selections, covering 32 distinct effects. Actors 15 through 17 share
  the Magus Sisters entries. Repeats select 09639 through 09646,
  including slots previously described as unused. The selector alone
  does not prove a particular story encounter calls them.
* Lose the second highway battle, wait for the input prompt and confirm.
  Two runs started 09714 on actor 0. Forcing only the language comparison
  in [battle setup](../src/game/battle/ms_battle.c) to 5 selected 09756
  twice and returned to the title after input. In contrast, the end hook
  in [MsEffectForceFree](../src/game/battle/ms_effect_common.c) and a forced
  604-tick run do not establish that 09715 is a Game Over screen.
* At the second battle's command prompt, force actor 0 to target actor 20.
  Compare `g_scene_state` in the [formation update](../overlays/group11/09559_delta_attack/formation_scene_update.inc.c).
  Twice, 09559 and 09711 followed states 0, 1, 3, 6, 8, 9, 13, 16, 21, 23,
  24 and 100. Both 09655 and 09712 went straight from 0 to 21, then
  through the same ending. These are full and short Delta Attack variants.
* The PAL payloads of 09350, 09637 and 09659 equal 09648 byte for byte.
  In two ordered probes of effects 306, 515, 593, 604, 611, 615, 662,
  667, 668, 671 and 713, the four relatives damaged the target.
  Effects 604 and 615 finished in 560 vertical blanks. Effects 306 and
  593 took longer. They share the implementation, with different timing.
  Their normal callers remain unknown.
* The wider forced sample covered all 113 slots without commands plus
  09626. Of these, 112 ended and none crashed. 09626 and 09705 did not
  finish within the test window. Forced playback alone cannot identify
  a normal caller. For instance, flags 0 and 1 installed and removed the
  draw callback in 09706, but the test could not identify the screen.

## Path consumers and rollout

Eight existing decomp tools depend on source paths or directory conventions.
The verifier resolves manifest-relative paths and qualifies each stem with
the parent folder. `overlay_map` and `overlay_targets` use the same identity.
`ctrace`, `lp64check`, `dedupe_types`, `merge_units` and `share_functions`
recognize the new layout. The [lookup tool](../tools/effect_names.py) also
checks the inventory and the usage counts. The migration updated four name
and symbol tables and twelve Markdown files. Directory counts changed in
[progress.json](progress.json). The overall quality totals stayed the same.

The 419 `units.json` files register 3,136 entries for 3,130 distinct PAL
sources. Shared sources use paths such as `../../group11/09120_fire/fire_burst.c`.
The JP [additional manifest](../overlays/group11/jp_060/sources.json)
has 47 entries, including 40 references to PAL units. The nine
[regional layouts](../config/overlay_targets) contain no source paths.
The two European pre-release builds share a layout.

**Keep manifest order at equal offsets.** Regional selection uses indices
into placements sorted by address. At 781 PAL positions several distinct
records start at the same address, involving 86 source paths. Using the
new paths to break ties would reorder 671 groups. The stable address sort
preserves the original order in every group. Across all ten releases,
589,927 placements retained their offsets, unit indices, selected source
indices and compiler variants.

The pilot identified three downstream tools in the PC import workflow
that depend on paths. Consumers should resolve paths relative to each
manifest and include the parent directory in generated identifiers and
wrapper names. There are 375 repeated stems across 1,510 distinct PAL
paths. Both Thunder initializers export `elemental_spell_ego_scene_init`.

## Checks

The pilot recompiled 113 affected object variants in a clean checkout.
The full migration retained the contents of all 4,101 sources outside
comments and include paths. The resolved include dependencies, registration
order and non-path fields of all 3,136 PAL entries stayed the same.
The [usage audit](../tools/effect_names.py) traces the renamed files to
586 effects across 4,173 release instances.

Use `make verify-targets-overlays` with all local bundles and `make shift-effects`
with PAL inputs. Two clean compilation jobs split the 3,441 object variants
between them. Verification matched all 720,184 discovered function instances
and 124,175,472 code bytes. The ten regional reports matched the baseline
byte for byte. All 584 PAL control links matched the disc. Each of the 584
outputs at each growth of `0x100`, `0x140` and `0x2000` matched the
corresponding pre-rename shifted link. Resident sources did not change
after the pilot. The ten existing EE builds were compared again with the
disc inputs and their recorded SHA-256 digests.
