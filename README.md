# Final Fantasy X decompilation

[![Discord](https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&logoColor=white)](https://discord.gg/arQfTWVf95)

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

All catalogued decompilable functions in the main executable and all 584 battle-effect overlays have matching C code.
The [code map](docs/codemap.svg) shows where handwritten assembly lives and how much of each binary is built from C.

| Part | Files | C coverage | Matched code | Proven handwritten assembly |
|---|---:|---:|---|---|
| Main ELF | 1 | 100% | 11,416 / 11,416 functions | 196 functions using `INCLUDE_HASM`, 14,580 bytes |
| Battle-effect overlays | 584 | 100% | 99,548 / 99,548 function instances in C | None |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 100% | 422 / 422 functions in C. The full 90,240-byte `.text` matches, including 67 SDK import stubs. | 24 Sony SDK modules |
| VU1 (`.vutext`) | 2 | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) | none |

C coverage excludes [proven handwritten assembly](docs/ASM_POLICY.md). Including that assembly in the denominator,
C accounts for **99.92% of known EE function bytes** across the main ELF and overlays.
The remaining **14,580 bytes** belong to functions classified as handwritten assembly.

| Scope | Bytes matched in C | Known function bytes | C share |
|---|---:|---:|---:|
| Main ELF | 2,056,348 | 2,070,928 | 99.30% |
| Overlays, counting every copy | 17,342,680 | 17,342,680 | 100% |
| Combined EE | 19,399,028 | 19,413,608 | 99.92% |

The [overlay report](docs/overlay-progress.json) estimates **1,576,788 bytes** across 4,219 distinct function bodies.
Counting each copy in its own overlay gives 17,342,680 bytes. All 584 overlays match, including
the [CLUT renderer in 09341](overlays/group11/09341/ovl_09341_2b28.c) and the
[height-fog renderer in 09470](overlays/group11/09470/ovl_09470_3f40.c).
The C sources use inline VU0 and MMI instructions where needed.

Hover over a tile in the [SVG map](docs/codemap.svg) to see the overlay's function count and matched bytes.

### Reading the reconstructed code

A matching C body can still contain inline assembly and compiler workarounds. The remaining work includes
recovering types, naming fields and reducing [decompilation debt](docs/STYLE.md) while preserving the original bytes.

The [script executor](src/game/op/opus_294CD8.c) and [draw loop](src/game/op/opp_2AC750.c) now share
[typed callback tables and thread state](include/ffx/types.h). Scripts, particles and scene renderers use the same
[timed callback declarations](include/ffx/op_timed.h). The [trail emitter](overlays/trail_effect.h) and renderers
share a [ring buffer layout](overlays/trail_ring.h) that describes how to read points when a trail wraps
around the end of the buffer.

Sprite emitters and [particle trackers](overlays/tracker_update.h) share a
[scene traversal routine](overlays/p6_visit.h). It walks the children of a [P6 node](overlays/p6_node.h)
from last to first, saving the previous sibling before each callback so the current child can detach safely.
A matching visit mark skips the traversal and the subsequent emitter or tracker update.

[Scene 09088](overlays/group11/09088/scene.h) runs separate command streams for motion and sound.
The [motion interpreter](overlays/group11/09088/ovl_09088_18a8.c) can change playback speed before
starting the next motion. The [sound interpreter](overlays/group11/09088/ovl_09088_1b20.c) plays
successive cues in one tick until it reaches a wait or stop command.

[Particle objects](overlays/p8_types.h) store a [script callback table](include/ffx/script_slot.h)
at offset `0x108`. The [dispatcher](src/game/particle/eiProg/ppp_26A9A8.c) uses the script class’s
`callbackIndex` to select an entry. The [shared effect layouts](overlays/p8_effects.h) also describe
how a [sound task](overlays/group11/09193/ovl_09193_4f28.c) follows a target and how a
[fade task](overlays/group11/09116/ovl_09116_6110.c) interpolates colors after its delay expires.

The [part callback walker](src/game/particle/eiProg/ppp_266F10.c) passes a context to each live script.
[Scene 09168](overlays/group11/09168/ovl_09168_1298.c) uses that context to select up to 13 pointers
into the script’s work area. The [binding helper](overlays/particle_bindings.h) leaves an existing
pointer in place when its offset is zero.

The [particle runtime](overlays/particle_runtime.h) shows how five effects decide when a fade ends.
For example, [effect 09708](overlays/group11/09708/ovl_09708_open_10f8.c) subtracts 409 from the
alpha channel each step. It reads the result as a signed 16-bit value so a step that crosses zero
ends the fade even when the stored value wraps around.

The [MDC draw request](overlays/mdc_draw.h) describes the 112-byte block that overlay renderers fill
with color, matrix and lighting data. In [overlay 09558](overlays/group11/09558/model_node.h), character
and mesh effects share a linked list of draw nodes. The renderer walks backwards from the last node
and calls each node’s draw callback.

Scenes `09351`, `09607`, `09649` and `09656` embed that same request at different offsets in their
[scene structures](overlays/model_particle_scene.h). Their [shared setup](overlays/particle_draw_setup.h)
initializes the draw flags and packet pointer. In [scene 09351](overlays/group11/09351/ovl_09351_01b056f0.c),
each of eight targets has its own motion and shake parameters.

In [scene 09657](overlays/group11/09657/controller.h), the controller tracks elapsed frames for both the
scene and its current state. The [paired effect in 09693](overlays/group11/09693/paired_effect.h) shares
[actor and emitter types](overlays/p6_pair.h) with scene 09622 but activates only the first emitter.

[Scene 09115](overlays/group11/09115/script.h) stores the origin and two axes of an orbit in
`OrbitNode`. Its update command pairs that node with a point and an angle.
[Scene 09246](overlays/group11/09246/ovl_09246_24f8.c) tracks up to eight targets. Each slot contains
a character record, and the controller keeps a separate pending flag for each slot.

Run `python3 -P tools/status.py` for current numbers and `python3 -P tools/codemap.py` to regenerate the map.
See the [IOP and VU1 inventory](docs/IOP_VU_INVENTORY.md) for the other processors.

## Getting started

You'll need Python 3, Docker and your own PAL game ISO.
See the [build instructions](docs/BUILD.md).

For contributors: [source layout](docs/LAYOUT.md), [coding style](docs/STYLE.md), [portability](docs/PORTABILITY.md)
and [overlay guide](overlays/README.md). Join the project [Discord](https://discord.gg/arQfTWVf95) to coordinate work and chat.

## License

Project-authored source is released under the [MIT License](LICENSE).
[src/sdk/newlib](src/sdk/newlib/README.md) is the original newlib source, under the permissive licences in
[COPYING.NEWLIB](src/sdk/newlib/COPYING.NEWLIB) and in the files.

This repository contains no game data, proprietary SDK files or compiler binaries.
Final Fantasy X and related trademarks and copyrights belong to Square Enix.
