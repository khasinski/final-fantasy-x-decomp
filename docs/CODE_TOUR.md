# Code tour

Where to start reading, and how the shared types of the battle effects fit together.
For the frame callbacks and the per-container index, see [overlay architecture](OVERLAY_ARCHITECTURE.md).

## Scripts, callbacks and trails

The [script executor](../src/game/op/opus.c) and [draw loop](../src/game/op/opp_anim.c) share
[typed callback tables and thread state](../include/ffx/types.h). Scripts, particles and scene renderers use the same
[timed callback declarations](../include/ffx/op_timed.h). The [trail emitter](../overlays/shared/particle/trail/trail_effect.h) and renderers
share a [ring buffer layout](../overlays/shared/particle/trail/trail_ring.h) that describes how to read points when a trail wraps
around the end of the buffer.

## Scene traversal

Sprite emitters and [particle trackers](../overlays/shared/particle/path/particle_tracker_update.h) share a
[scene traversal routine](../overlays/shared/ego/node/node_visit.h). It walks the children of a [P6 node](../overlays/shared/ego/node/node.h)
from last to first, saving the previous sibling before each callback so the current child can detach safely.
A matching visit mark skips the traversal and the subsequent emitter or tracker update.

## Particles and scripts

[Particle objects](../overlays/shared/battle/effect_types.h) store a [script callback table](../include/ffx/script_slot.h)
at offset `0x108`. The [dispatcher](../src/game/particle/eiProg/pppHeap.c) uses the script class’s
`callbackIndex` to select an entry. The [shared effect layouts](../overlays/shared/sound/sound_and_fade.h) also describe
how a [sound task](../overlays/shared/sound/sound_follower_update.c) follows a target and how a
[fade task](../overlays/shared/color/fade_update.c) interpolates colors after its delay expires.

The [part callback walker](../src/game/particle/eiProg/pppMain.c) passes a context to each live script.
[Scene 09168](../overlays/group11/09168_dispel/bind_particle_callbacks.c) uses that context to select up to 13 pointers
into the script’s work area. The [binding helper](../overlays/shared/particle/particle_bindings.h) leaves an existing
pointer in place when its offset is zero.

The [particle runtime](../overlays/shared/particle/particle_resource_bindings.h) shows how five effects decide when a fade ends.
For example, [effect 09708](../overlays/group11/09708_tidus_yuna_dive/second_ripple.c) subtracts 409 from the
alpha channel each step. It reads the result as a signed 16-bit value so a step that crosses zero
ends the fade even when the stored value wraps around.

## Drawing

The [MDC draw request](../overlays/shared/draw/mdc_draw.h) describes the 112-byte block that overlay renderers fill
with color, matrix and lighting data. In [overlay 09558](../overlays/group11/09558_passado/character_overlay.h), character
and mesh effects share a linked list of draw nodes. The renderer walks backwards from the last node
and calls each node’s draw callback.

Scenes `09351`, `09607`, `09649` and `09656` embed that same request at different offsets in their
[scene structures](../overlays/shared/particle/model_particle_scene.h). Their [shared setup](../overlays/group11/09351_hellfire/particle_setup_draw.h)
initializes the draw flags and packet pointer. In [scene 09351](../overlays/group11/09351_hellfire/target_fall.c),
each of eight targets has its own motion and shake parameters.

All 584 overlays match, including the [CLUT renderer in 09341](../overlays/group11/09341/overlay_draw.c) and the
[height-fog renderer in 09470](../overlays/group11/09470_vitality/mdc_draw.c).
The C sources use inline VU0 and MMI instructions where needed.

## Scene controllers

[Scene 09088](../overlays/shared/target/target_list_scene.h) runs separate command streams for motion and sound.
The [motion interpreter](../overlays/group11/09088/motion_sequence_update.c) can change playback speed before
starting the next motion. The [sound interpreter](../overlays/group11/09088/sound_update.c) plays
successive cues in one tick until it reaches a wait or stop command.

In [scene 09657](../overlays/group11/09199_thors_hammer/actor_controller.h), the controller tracks elapsed frames for both the
scene and its current state. The [paired effect in 09693](../overlays/group11/09693_power_wave/side_effect.h) shares
[actor and emitter types](../overlays/shared/ego/paired_effects.h) with scene 09622 but activates only the first emitter.

[Scene 09115](../overlays/group11/09115_aerospark/orbit.h) stores the origin and two axes of an orbit in
`OrbitNode`. Its update command pairs that node with a point and an angle.
[Scene 09246](../overlays/group11/09246_tail/scene_task.c) tracks up to eight targets. Each slot contains
a character record, and the controller keeps a separate pending flag for each slot.
