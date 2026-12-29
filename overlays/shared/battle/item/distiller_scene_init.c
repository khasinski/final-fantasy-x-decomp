/* Effect 09076 (Mana Distiller): plays one particle part with a sound at the first target and applies the hit result
 * to all targets 20 frames later. The effect ends when the particle is done. Also used by 09084 (Power Distiller),
 * 09094 (Ability Distiller) and 09092, each with its own particle data; the shared body is
 * overlays/shared/battle/item/item_distiller_scene.inc.c. */
#define DISTILLER_START_ARG4 20
#define DISTILLER_START_SCALE 0.06f
#include "item_distiller_scene.inc.c"
