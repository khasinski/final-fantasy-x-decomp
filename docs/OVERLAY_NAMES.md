# Battle effect names

The [folder map](../config/effect_names.tsv) covers 584 PAL effects and both
JP-only slots. The [source map](../config/overlay_sources.tsv) covers all 4,101
C files, headers and fragments at `304b702c4`. The rename changed 4,100
paths. Only the scene header for 09086 retained its original path. No unit
was split or merged.

The readability work added nine headers later, listed with the status `keep`,
and removed four: `effect_messages.h` of 09615 and `ego_nodes.h` of 09431 had
no user left, and in `shared/particle` the types of `particle_node_init.h` and
`beam/energy_ray_vector_node.h` were copies of `EgoThCst` and `EgoVec`.

## Follow an old link

Run these commands from the repository root. They need no disc image.
In the standalone [code map](codemap.svg), hover over a battle-effect
tile for the PAL effect number, current label and confidence.

```sh
python3 -m tools.effect_names 09118
python3 -m tools.effect_names ovl_09224_0c48.c
python3 -m tools.effect_names shared/script/opus/script_start.inc.c
python3 -m tools.effect_names --check
```

For example, the old Water Spurt unit at offset `0xc48` is now
[trail_and_impact.c](../overlays/group11/09224_water_spurt/trail_and_impact.c).
The [manifest](../overlays/group11/09224_water_spurt/units.json) still gives
the exact link address. The lookup accepts the original path, the review
path and the current path. It lists every match for an ambiguous basename.
The verifier requires an unambiguous selector. The older
[overlay_names.tsv](../config/overlay_names.tsv) describes function names.

## Folder decisions

`effect` is the decimal runtime number. `container` is the five-digit PAL
file index, normally 9044 plus that number. The two rows prefixed `jp_`
use Japan's base of 8800. JP 060 is file 08860. JP 777 is file 09577,
a debug copy of effect zero. PAL 09577 is a different effect.
Use the release and effect together for cross-region lookups.

* **565 PAL subjects** have supporting evidence. The [command list](BATTLE_EFFECTS.md)
  supplies 471 slots. Only 470 have meaningful names. Command 254 leaves
  09626 unresolved. An additional 51 names come from 22 summon slots,
  24 event or battle selections, two formation variants and three byte-identical
  relatives of Energy Blast. The [PAL probes](OVERLAY_PROBES.md) support 44
  more names, including 36 of the 44 slots with only visual notes.
* **19 PAL numbers** remain bare. These include the generic command,
  eight unconfirmed visual notes and ten other unknown subjects.
  The JP-only scene 060 also has no confirmed subject.
* **421** PAL folders exist. Of these, 405 have descriptive suffixes and
  16 retain only the number. There are 419 manifests. Blind Ball and Mute
  Ball each have a source folder and share the manifest in 09329.
  The map marks the initial 20 directories as `pilot` and the remaining
  folders as `directory`. The 163 PAL slots without folders and the JP
  debug copy are `virtual`. Their code is registered elsewhere.

A common subject covers spells and items that play the same effect.
Suffixes distinguish `_underwater`, `_short` and language selections such as
`_de` or `_jp_fr`. See [the PAL selectors and actor evidence](#pal-language-selectors).
One container can have several uses. For example, 09641 is both a secondary
Aerospark entry and the repeat Ixion summon. The map records both and uses
the actor-specific selector for the folder. The numbers distinguish repeated
command labels. The command text comes from the game. The folder names are ours.

## File decisions

Each row gives the current path in `new_path`, its basis, a concrete
observation, confidence, effect count, instance count and status.
`pilot` identifies the first 98 moves, `renamed` the later ones, `keep` the
unchanged path and `removed` a file deleted after the renames. The `previous_path` column preserves the
intermediate spelling for 2,569 paths that had already changed once,
including 63 from the pilot. The folder map uses `previous_folder`
for the same purpose. The final review changed 2,597 paths relative
to `f6d69bcbda`, including 1,234 changes to the filename itself.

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

The inventory at the rename includes 3,138 ordinary C files, 692 headers, 262 included
C fragments and nine other includes. The [usage audit](../tools/effect_names.py)
counts each logical effect once and each release/effect pair once, across
all ten releases. It follows regional substitutions, whole and partial units,
donor imports, JP-only placements and transitive quoted includes. These are
static dependencies. Conditional includes count even when a particular
preprocessor branch is inactive.

### Where code lives

Of the **1,467 files** used by multiple effects, 494 live with a primary
effect in `group11/`, 143 in 13 named [families](../overlays/families)
and 830 under [shared](../overlays/shared). The corresponding counts for
the 949 separately compiled C files are 322, 96 and 531. Ownership follows
the full set of users across releases, including JP substitutions.

* A variant points to its family's implementation, such as
  [short Zanmato targets](../overlays/group11/09478_zanmato/slice_targets_short.c),
  [the enemy hammer scene](../overlays/group11/09208_thors_hammer/enemy_scene_init.c)
  or [Wakka's slot start](../overlays/group11/09609_wakka_reels/slot_start.c).
* Effects with several equally valid owners use a family folder. For
  instance, [elemental spells](../overlays/families/elemental_spells)
  share a template across elements and tiers. Wakka's shots and reels
  share [overdrive mechanics](../overlays/families/wakka_overdrive).
* Cross-subject code follows the class or subsystem. The 830 files under
  `shared/` occupy 45 directories with files. The [Ego classes](../overlays/shared/ego)
  keep node, camera, character, particle, draw, task and math operations
  together. [Opus startup](../overlays/shared/script/opus/script_start.inc.c)
  reaches 120 effects. [Point distance](../overlays/shared/math/point_distance.c)
  reaches 159. Separate implementations and compiler variants keep their
  own units. The tree does not establish original compilation boundaries.

All **2,400 single-effect files** live in `group11/`. Blind Ball and Mute
Ball use 09330 and 09331 with the 09329 manifest. The long Zanmato slice
uses 09478. The **234 files without a user** were
[deleted afterwards](#files-outside-the-release-builds).

### Naming and review

Use the subject before the action. The containing folder can supply
the subject when there is only one possible owner.

* `effect_init` acquires resources such as OEF2 records and prepares
  effect-wide targets, pools or render state.
* `scene_init` initializes the particular sequence, its particles or
  script. `scene_start` queues the task that runs it.
* `scene_task` runs a scheduled scene callback. `scene_update` advances
  the scene on a frame tick. `script_task` runs a scripted sequence.
* `draw` submits geometry or packets. `cleanup` releases resources.
  Keep `scene.c` for a unit covering several phases. Qualify specific
  operations by their object, for example `camera_track_step.c`.

The [code review](overlay-name-review.tsv) records 1,111 comparisons
against implementations at `f6d69bcbda`. Of all 261 medium-confidence
files, 48 changed basename and another 41 changed directory only.
Of 850 high-confidence files sampled, 575 changed basename and another
88 changed directory only. These counts include vocabulary changes.
The `change` column records a basename change first when both changed.

### PAL language selectors

`FFXGetLang` calls `TkGetLang` in `src/game/platform/ffx_mode.c`. The latter reads
`g_TkLang` (PAL 0x567eb0). `MsSetCountryName` (0x1ad008) maps the seven values
to strings in SCES_504.90 at 0x56dfc8 + 8 × value. Independently,
`GetSaveProductCode` (0x1672c0) selects product strings at 0x56bf00–0x56bf90.

| Value | Game code | Product | Wakka effects on land / underwater |
|---|---|---|---|
| 0 | jp | SLPS-25088 | 697 / 698 |
| 1 | us | SLUS-20312 | command defaults |
| 2 | de | SCES-50492 | 691 / 692 |
| 3 | fr | SCES-50491 | 697 / 698 |
| 4 | it | SCES-50493 | 695 / 696 |
| 5 | es | SCES-50494 | 693 / 694 |
| 6 | uk | SCES-50490 | command defaults |

`MsGetMagicEffNum` (0x1d1ff8) applies these overrides to overdrive kinds
0x24, 0x34, 0x44 and 0x54. `MsBattleExe` (0x1adf90) selects game over 712
for value 5 and 670 otherwise. Folder suffixes follow the game's country
codes. The shared `jp_fr` selection identifies two switch cases. It does
not establish which text is visible, or that both values occur in normal
PAL play.

### PAL monster commands

Numbers below identify files in the PAL disc table. Command IDs are hexadecimal.
`MsBtlReadMonster` selects group 0x10, starting at file 8683. For monster
0x1nnn, `MsGetChrID` returns the low 12 bits. `Mon_AttachData` follows
`BattleMonsterFile.dataOffset` at +0x0c. In that block, `commands[16]` begins
at +0x50 and the text pool at +0x80. `MsSetRamChr` adds the low 16 bits
of `name` to the pool. Commands in file 10088 start at 6000. The effect
pair at record +0x10 selects containers by adding 9044.

Each of the following monsters lists Death and Possessed by Yu Yevon! in
slots 0 and 1. The first seven names use character macro 0x13.
`TOGetChangeMacroAddress` subtracts 0x30 from its second byte, giving actor
IDs 8–14. File 10111 contains the default names at entries 14–20. Each
monster script also uses a signature attack matching that actor's command
in file 10070. Cindy, Sandy and Mindy have literal names and identical pairs.

| Actor | File | Death | Possession | Containers | Script cross-check |
|---|---|---|---|---|---|
| Valefor | 8846 | 60CA | 60E7 | 09666 / 09674 | 60D3 Sonic Wings |
| Ifrit | 8847 | 60CB | 60E8 | 09667 / 09675 | 60D7 Hellfire |
| Shiva | 8849 | 60CC | 60EA | 09668 / 09676 | 60DB Diamond Dust |
| Ixion | 8848 | 60CD | 60E9 | 09669 / 09677 | 60D9 Thor's Hammer |
| Bahamut | 8850 | 60CE | 60EB | 09670 / 09678 | 60DD Mega Flare |
| Yojimbo | 8852 | 60CF | 60EC | 09671 / 09679 | 60E0 Kozuka |
| Anima | 8851 | 60D0 | 60ED | 09672 / 09680 | 60DF Oblivion |
| Magus Sisters | 8861–8863 | 60EF | 60EE | 09673 / 09681 | 60E6 Delta Attack in 8861 |

For script evidence, start at `scriptOffset + ScrBlobQ.codeOffset` and walk
`codeBytes` using `AtelCommandHasOperand` and `AtelFetchCommandMain`.
Opcode AE pushes a signed 16-bit constant and D8 calls a native. Examples
include 700B (direct command), 7037 (add command), 705A (absolute command)
and 7117 (death command). Thus Geosgaeno (8792) and Spectral Keeper (8812)
set death commands 6030 and 60B4 even though neither appears in the
corresponding 16-slot list. The script offsets in the evidence are from
the beginning of each decoded file.

These names describe PAL users. Several overlays serve multiple actors.
Chocobo Eater and Earth Eater share 601C, and Spherimorph and Greater
Sphere share 6067. Only Chocobo Eater has the separate sinking death 601D.
No direct monster command or matching immediate in the scanned monster
and encounter scripts established an actor for 602C. The two Power Wave
commands share both Yu Pagoda users, so ownership cannot distinguish them.

### Files outside the release builds

These 234 files are no longer in the tree. The source map keeps their rows
with the status `removed`, so old names still resolve. Their last version and
`docs/overlay-unselected.tsv`, which gives a reason for each, are at `4d2e90eb7d`.

Tracing the selected sources and quoted includes across all ten layouts
left 234 files unreachable. The two Delta Attack draw wrappers repeat
the macro and body inclusion already present in the selected scenes.
Of the other 232 files, 231 have no incoming include and the debug GIF
packet header has one incoming include from an unreachable header.
For each of those 232, the cited commit drops a specific inclusion visible
in its first parent. It need not be the last such removal. A zero count
describes the source layout and says nothing about whether an effect runs.

## Earlier runtime evidence

The pilot observations below use a local PC build with PAL inputs. They describe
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
  twice and returned to the title after input. At the pilot stage the end
  hook in [MsEffectForceFree](../src/game/battle/ms_effect_common.c) and
  a forced 604-tick run left 09715 unresolved. The subsequent
  [emulator probes](OVERLAY_PROBES.md) identified its white background.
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
the full subject path. `overlay_map` and `overlay_targets` use the same identity.
`ctrace`, `lp64check`, `dedupe_types`, `merge_units` and `share_functions`
recognize the new layout. The [lookup tool](../tools/effect_names.py) also
checks the inventory and the usage counts. The migration updated four name
and symbol tables and twelve Markdown files. Directory counts changed in
[progress.json](progress.json). The overall quality totals stayed the same.

The 419 `units.json` files register 3,136 entries for 3,130 distinct PAL
sources. Shared sources use paths such as `../../shared/ego/task/task.c`.
The JP [additional manifest](../overlays/group11/jp_060/sources.json)
has 47 entries, including 40 references to PAL units. The nine
[regional layouts](../config/overlay_targets) contain no source paths.
The two European pre-release builds share a layout.

**Keep manifest order at equal offsets.** Regional selection uses indices
into placements sorted by address. At 781 PAL positions several distinct
records start at the same address, involving 86 source paths. The initial
full map would have reordered 671 groups with a path tiebreaker. The stable address sort
preserves the original order in every group. Across all ten releases,
589,927 placements retained their offsets, unit indices, selected source
indices and compiler variants.

**Object names** use every directory below `overlays/`, omitting the
`group11/` prefix, joined with two underscores and followed by the stem.
For instance, `shared__ego__task__task` identifies the Ego task unit.
383 stems occur more than once among 1,566 distinct PAL source paths.
Repeating a placement of one file is valid. Two files resolving to one
object name cause a registration error. The verifier rejects ambiguous
`--unit` arguments before compilation.

## Checks

The pilot recompiled 113 affected object variants in a clean checkout.
The full migration retained the contents of all 4,101 sources outside
comments and include paths. All 9,258 quoted includes, the registration
order and non-path fields of all 3,136 PAL entries stayed the same.
The [usage audit](../tools/effect_names.py) traces the renamed files to
586 effects across 4,173 release instances.

Use `make verify-targets-overlays` with all local bundles and `make shift-effects`
with PAL inputs. Two clean compilation jobs split the 3,441 object variants
between them. Verification matched all 720,184 discovered function instances
and 124,175,472 code bytes. The ten regional reports matched the baseline
byte for byte. All 584 PAL control links matched the disc. Each of the 584
outputs at each growth of `0x100`, `0x140` and `0x2000` matched the
corresponding pre-rename shifted link. The resident check rebuilds all
ten EE ELFs, compares their bytes and SHA-256 digests with disc inputs,
runs `make verify-targets-iop` and repeats the
[altered-PAL test](REGIONAL_DATA.md) for all nine other images.
