/* Effect 09090 (Speed Distiller): starts the particles of the item and its sound at the first target and applies the
 * command's result on their first frame; the effect ends when the particles are finished. The code is the start
 * function that the distiller items share (shared/battle/item/item_distiller_scene.inc.c); only the particle scale 0.06 and the frame of the
 * hit are set here. */
#define OVL_9076_FUNC item_distiller_scene_init
#define OVL_9076_ARG4 0
#define OVL_9076_ARG6 0.06f
#include "shared/battle/item/item_distiller_scene.inc.c"
