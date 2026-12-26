# Code tour

Where to start reading, and how the shared types of the battle effects fit together.
For the frame callbacks and the per-container index, see [overlay architecture](OVERLAY_ARCHITECTURE.md).

## Scripts, callbacks and trails

The [script executor](../src/game/op/opus_294CD8.c) and [draw loop](../src/game/op/opp_2AC750.c) share
[typed callback tables and thread state](../include/ffx/types.h). Scripts, particles and scene renderers use the same
[timed callback declarations](../include/ffx/op_timed.h). The [trail emitter](../overlays/trail_effect.h) and renderers
share a [ring buffer layout](../overlays/trail_ring.h) that describes how to read points when a trail wraps
around the end of the buffer.

## Scene traversal

Sprite emitters and [particle trackers](../overlays/tracker_update.h) share a
[scene traversal routine](../overlays/p6_visit.h). It walks the children of a [P6 node](../overlays/p6_node.h)
from last to first, saving the previous sibling before each callback so the current child can detach safely.
A matching visit mark skips the traversal and the subsequent emitter or tracker update.

## Particles and scripts

[Particle objects](../overlays/p8_types.h) store a [script callback table](../include/ffx/script_slot.h)
at offset `0x108`. The [dispatcher](../src/game/particle/eiProg/ppp_26A9A8.c) uses the script class’s
`callbackIndex` to select an entry. The [shared effect layouts](../overlays/p8_effects.h) also describe
how a [sound task](../overlays/group11/09193/ovl_09193_4f28.c) follows a target and how a
[fade task](../overlays/group11/09116/ovl_09116_6110.c) interpolates colors after its delay expires.

The [part callback walker](../src/game/particle/eiProg/ppp_266F10.c) passes a context to each live script.
[Scene 09168](../overlays/group11/09168/ovl_09168_1298.c) uses that context to select up to 13 pointers
into the script’s work area. The [binding helper](../overlays/particle_bindings.h) leaves an existing
pointer in place when its offset is zero.

The [particle runtime](../overlays/particle_runtime.h) shows how five effects decide when a fade ends.
For example, [effect 09708](../overlays/group11/09708/ovl_09708_open_10f8.c) subtracts 409 from the
alpha channel each step. It reads the result as a signed 16-bit value so a step that crosses zero
ends the fade even when the stored value wraps around.

## Drawing

The [MDC draw request](../overlays/mdc_draw.h) describes the 112-byte block that overlay renderers fill
with color, matrix and lighting data. In [overlay 09558](../overlays/group11/09558/model_node.h), character
and mesh effects share a linked list of draw nodes. The renderer walks backwards from the last node
and calls each node’s draw callback.

Scenes `09351`, `09607`, `09649` and `09656` embed that same request at different offsets in their
[scene structures](../overlays/model_particle_scene.h). Their [shared setup](../overlays/particle_draw_setup.h)
initializes the draw flags and packet pointer. In [scene 09351](../overlays/group11/09351/ovl_09351_01b056f0.c),
each of eight targets has its own motion and shake parameters.

All 584 overlays match, including the [CLUT renderer in 09341](../overlays/group11/09341/ovl_09341_2b28.c) and the
[height-fog renderer in 09470](../overlays/group11/09470/ovl_09470_3f40.c).
The C sources use inline VU0 and MMI instructions where needed.

## Scene controllers

[Scene 09088](../overlays/group11/09088/scene.h) runs separate command streams for motion and sound.
The [motion interpreter](../overlays/group11/09088/ovl_09088_18a8.c) can change playback speed before
starting the next motion. The [sound interpreter](../overlays/group11/09088/ovl_09088_1b20.c) plays
successive cues in one tick until it reaches a wait or stop command.

In [scene 09657](../overlays/group11/09657/controller.h), the controller tracks elapsed frames for both the
scene and its current state. The [paired effect in 09693](../overlays/group11/09693/paired_effect.h) shares
[actor and emitter types](../overlays/p6_pair.h) with scene 09622 but activates only the first emitter.

[Scene 09115](../overlays/group11/09115/script.h) stores the origin and two axes of an orbit in
`OrbitNode`. Its update command pairs that node with a point and an angle.
[Scene 09246](../overlays/group11/09246/ovl_09246_24f8.c) tracks up to eight targets. Each slot contains
a character record, and the controller keeps a separate pending flag for each slot.
