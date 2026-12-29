/* Effect 09261 (Ether): start function of the item effect. It plays one particle part with its sounds at the first
 * target, applies the result of the item on frame 15 and ends the effect when the particles are finished. Also used
 * by 09263 (Turbo Ether). */
#define OVL_9076_FUNC item_distiller_scene_init
#define OVL_9076_ARG4 15
#define OVL_9076_ARG6 0.15f
#include "item_distiller_scene.inc.c"
