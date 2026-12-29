# Battle effects after matching

The useful unit of analysis is a **loaded image, its entry table and its data**.
The C file that supplied a matching function can live in another container's
directory. For example, 09117 and 09201 have identical bytes throughout the
inferred code interval `[0x01B00828, 0x01B0A51C)`, covering 64 functions.
Their camera data differs, as do the first instructions of the Opus programs
at `0x01B0FC00`. Changing a shared function to explain that scene difference
would miss the input that actually changed.

These are static observations on PAL SCES_504.90. Names such as `EgoNode`
survive in the images. Group labels below describe observed behavior or
layout. The original build targets, source language and team boundaries
remain unknown.

## Reproduce the index

After [extracting the containers](../overlays/README.md), run these commands from the root.

```sh
python3 -P tools/overlay_map.py
python3 -P tools/overlay_architecture.py
python3 -P tools/overlay_architecture.py --container 9047
python3 -P tools/overlay_architecture.py --all > build/overlay-map/architecture.json
```

[The indexer](../tools/overlay_architecture.py) reads the original images,
the function boundaries from `build/overlay-map/functions.json` and the current
verifier manifests. It returns EE addresses and one matching C source per
target. Overlapping matches can include generic stubs. The older TU and family
reports rank open work, so their empty state at full coverage says little
about shared architecture. Function splits and address-normalized hashes
inherit the [map's limitations](../tools/overlay_map.py).

## One host, two frame phases

[MsEffectFileNumber and MsEffectRead](../src/game/battle/ms_effect.c) map
an effect number through adjacent entries of `g_BtlEffectFiles`. A disc index
such as 09047, a logical effect number and a live effect key are different
identities. The character and event loaders both target `0x01B00000`, also
the [upper boundary of the normal heap](../src/game/main/mem.c).
They share the same [entry prefix](../include/ffx/effect_overlay.h).

For a character effect (kind 2), start runs in state 4. `MsEffectReady`
moves 4 to 5 and `MsEffectTerminate` expects 5 before moving to 6.
`MsEffectFree` calls release in state 6. The event path uses kind 0x80 and
separate state. Both paths participate in `MsEffectProcess`, which calls
the resident Opus entry first, then active character and event entries.

[The main loop](../src/game/main/sg_main.c) calls `beforeCamera` (phase 0, +0x0C) before
camera processing and `drawPass` (phase 1, +0x10) before
`op_ot_draw`. Zero execution steps still have fallback calls, subject to
the surrounding gates. A phase name describes **when** a callback runs.
Its work can include waiting for resources, updating tasks or drawing.

## Six profiles across 584 images

### 226 with writable frame callbacks

All 226 start with +0x0C pointing at the same stub as +0x08. The +0x10
callback checks readiness and motion, then stores two new functions into the
header. The indexer decodes the stores and verifies the calls and their MIPS
delay slots in the replacement functions. Phase 0 runs group 1. Phase 1
runs group 0 followed by group 2. All lead to the same
[task runner](../overlays/shared/task/effect_run_tasks.c).
See the [complete transition in 09053](../overlays/shared/battle/cast_motion_wait.c)
and [another gate in 09062](../overlays/shared/battle/effect_wait_ready.c).
The readiness argument differs. A static call graph rooted only in the
initial vectors misses the steady-state schedule.

**80 of these 226 also contain a 53-entry interpreter table.** All have the
same handler offsets relative to the first handler. The indexer finds the
ascending, zero-terminated function-pointer run before code. The table
starts at `0x01B00FB0` in 09206 and `0x01B01110` in 09478.
[The first seven operations in 09478](../overlays/group11/09478_zanmato/script_flow.c)
share a C unit with camera shake. [In 09206](../overlays/shared/script/script_control.c)
they sit with the other control operations. Opcode 0 waits, 5 calls, 6 returns,
8 waits for a callback, 12 stops and [24 sets screen depth](../overlays/shared/script/effect_script_camera.c).
The [usual interpreter](../overlays/shared/script/script_interpreter.c) has
70 placements. [Ten others](../overlays/families/wakka_shots/shot_script.c)
first check `Sg_GetCurExecFrames`. The P7, P8 and P9 project labels therefore
cross the boundary of one runtime. This VM is an optional component.

### 131 Opus extensions

[Resident initialization](../src/game/op/op_effect.c) builds pool 0.
[Overlay initialization](../overlays/shared/script/opus/script_start.inc.c)
uses pool 1, capacity 512 and OEF2 table 1, entry 0. Exactly these 131
images have a nonempty table 1. The relocation source contains the relative
offset used to recover the program before any runtime fixups.

[OpusCallbacks](../include/ffx/types_op.h) extends the common 0x40-byte
prefix. The [resident interpreter](../src/game/op/opus.c) uses
bit 8 to select the command table at +0x7C. The [draw loop](../src/game/op/opp_anim.c)
uses bit 7 to select +0x78. The index reports the span up to the draw table
and the first three draw words. The actual opcode bounds remain unknown.
The +0x58 entry is populated in all 131 images. In [09065](../overlays/shared/script/opus/runtime.c),
`func_01B01008` clears cached references to resources from OEF2 table 8.
The +0x64 entry points to an eight-byte stub
except in 09168 and 09169, where it points to a
[particle binding routine](../overlays/group11/09168_dispel/bind_particle_callbacks.c).
A pointer alone does not establish a live caller.

Grouping by the ordered sequence of `hash_res` values yields eight groups,
the largest containing 117 images. This masks internal addresses and can
hide changes in call targets. The exact-byte example above is a stronger
test for one pair. Another variation is [a second fixup pass](../overlays/shared/script/opus/script_with_bank_start.inc.c)
in seven loaders. It supplies additional resource data to the same header.

### 116 Ego object systems

In 09047 the two [phase bodies](../overlays/shared/ego/effect_tick.c)
link at `0x01B030C8` and `0x01B031A8`. The first polls readiness and advances
the state at `0x01B00044`. At state 4 the second runs the task queue and
visits the transform and both scene roots. It signals completion when the
queue is empty and the second root has no children.

The first pointer of an Ego object identifies an [EgoClass](../overlays/shared/ego/ego.h).
On EE the 16-byte name is followed by the method count at +0x10, a link
at +0x14 and a variable-length array of method pointers at +0x18.
Across 2,323 records, **75 distinct names** each have a consistent link
target by name and method count. All 4,414 method pointers land on mapped
function starts.

The [Ego method index](ego-methods.tsv) groups these pointers into 247
distinct mappings from class and slot to C function and source file.
Filter `images` by the five-digit image number to select a placement.
`reference_address` is the EE target in `reference_image`. The same C
function can have other addresses in the other images. `EgoBs` has no
methods, so the index covers the other 74 names.

To check a row, read the zero-based slot from the descriptor at
`+0x18 + 4 * slot` in the reference image. Find the unit in the verifier
manifest whose source and layout cover the target. Subtract that layout's
`text_start` from the target and look up the resulting offset among the
compiled object's text symbols with `mipsel-linux-gnu-nm -n`. The index
records the immediate target, including forwarding functions and stubs.
For overlapping matches it uses the source selected by the indexer.

The class names come from the image. Method roles are descriptive.
Slot zero stays class-specific. For node visits the [full packet](../overlays/shared/ego/node/node.h)
and [short packet](../overlays/shared/ego/node/short_visit.h) share the current node,
completion byte and mark at offsets 0, 4 and 5 on EE. They occupy 16 and
8 bytes respectively. Scene-specific views can extend a common prefix.
For example, the [09194 ring](../overlays/shared/ego/node/wrap_ring_children.c)
places storage at +0x1C, while the [09114 ring](../overlays/shared/ego/node/attach.h)
places capacity and stride there and storage at +0x20.

The links suggest a class hierarchy. `EgoCtrl` links to `EgoNode`, which
links to `EgoBs2`. `EgoStdMat` links through `EgoMat` to `EgoCtrl`.
`EgoTask` links through `EgoTaskItm` and `EgoListItm` to `EgoBs2`.
`EgoBs` has no link. In every copy, `EgoBs2` links to a zero word at its
own +0x1C. Preserve this exception. No named base is established there.

* In 09047 the [group initializer](../overlays/shared/ego/character/targets_init.c)
  installs `0x01B025B0`, named `EgoTgts`. Its second method at +0x1C is
  [the child walker](../overlays/shared/ego/node/node_visit.c).
  The visit packet carries the current node, completion flag and visit mark.
* [The task constructor](../overlays/shared/ego/task/task_init.c)
  installs `EgoTask` at `0x01B02790`. [The ring walker](../overlays/shared/ego/task/task_queue.c)
  calls method 2 (`run`, +0x20), which resolves to
  [the task callback check](../overlays/shared/ego/task/task.c).
  On this branch method 1 (`unlink`, +0x1C) takes the address of a list
  link. In 09047 it resolves to [0x01B0B950](../overlays/shared/ego/node/unlink_item.c).
  The queue itself has a separate `EgoTaskTag` descriptor at `0x01B027D8`.
  Its method 1 is the ring walker at `0x01B0BD50`. The embedded sentinel
  is only an `EgoListItm` and the loop skips it before dispatching `run`.
* In 09115 the second method of `EgoAncBld` resolves to the
  [sprite emitter](../overlays/group11/09115_aerospark/sprite_emitter_update.c).
  Its chain runs through `EgoRing` and `EgoTbl` to `EgoCtrl`. Each of the five
  images containing this class has a different visit target. In 09433
  [the emitter](../overlays/group11/09433_ring_appearance/attachment_visit.c)
  follows a joint on an attached character.
* In 09317 the [scene initializer](../overlays/group11/09317_double_reaper/slash_start.c)
  sets the same object as the task and callback context, then enqueues
  its link. The [callback](../overlays/group11/09317_double_reaper/slash.c)
  reads state at +0x18 and passes the link to the shared unlink routine.

These links provide names and structural evidence. They do not prove C++
inheritance, runtime parent lookup or one universal method signature.
[09114](../overlays/group11/09114_ixion_summon/ixion_summon_wait_motion.c) also shows why
the descriptor family alone cannot predict phase ownership. It advances
the scene in phase 0 and leaves phase 1 as a stub.

### 50 with sparse vectors

Only +0x20 and +0x3C are populated in the optional vector area. In 38
images the strings `tt_scene_init` and `tt_scene_close` both survive.
All 38 lack an ATEL camera pointer. Treat the other 12 as a layout match
until their provenance is clearer.

### 40 RCEF clients

[09237](../overlays/group11/09237_malboro_bad_breath/target_hit.c) creates a task with
the [resident RCEF scheduler](../src/game/rc/rcefMain.c). Across all 40,
+0x04 calls `rcefMainFini`, +0x08 and +0x0C call the two environment setters
and +0x10 calls `rcefMainProcRunAfter`. The scheduler advances tasks and
terminates the effect when they finish. Resolve by address against current
`config/funcs.txt` when older map labels disagree.

### 21 with standalone PPP data

Each has a separate tagged [HeapCfg](../include/ffx/particle_slot.h) with
first byte 0x31 or 0x32, matching counts and a parts offset equal to
`0x20 + 16 * partCount`. All their OEF2 directories have empty table 8.
[09227](../overlays/group11/09227_worm_swallow/effect_init.c) passes `0x01D01550`
directly to `_pppInitData` and separately loads OEF2 at `0x01D15500`.
This groups a packaging choice. It does not imply a common scheduler.

## Resource boundaries and next reconstruction steps

The index finds 645 packed [OEF2 directories](../include/ffx/oef2.h).
531 images have one, 49 have two and four have four. It checks a 16-byte
prefix with three zero words and a final word of the form `0x50xxxxxx`,
the directory signature and the bounds of the [relocation header](../src/game/op/op_oef2.c).
The tagged length counts whole 16-byte units. Camera data can have a partial
last unit. Use its fourth word as the observed end offset.

At +0x1C, 532 pointers target ATEL camera packages, 51 are null and
**09252 points directly at its own OEF2 directory** at `0x01B0CD80`.
Its Opus program begins at `0x01B0D310`. [MsAtelCamRegist](../src/game/battle/ms_atel.c)
uses the two offsets without checking the section count. Whether 09252
ever reaches that path requires a runtime trace. In 09237 camera data
follows OEF2, while in 09047 it precedes it. Treating +0x1C as a universal
start of resources loses earlier blocks.

The next step is to expose the post-load callbacks and VM tables in the call graph. For
Opus, compare the entry programs of 09117 and 09201 before naming more
scene functions. Keep the existing source placements until a reconstructed
table can reproduce its original data bytes as well as the matched code.
