/* Effect 09478 (Zanmato): starts the long scene, with one effect script for the action and one for the camera, sounds
 * and blur. The sword is a model of its own, which is put in front of the target list as target 0. If every target
 * can be cut, their models are sliced in two; if one target is immune, none is cut. The damage follows 55 frames
 * later in both cases, and only then one part of each cut model flies up turning while both fade out. Effect 09654 is
 * the short version. */
#include "shared/battle/attack/paired_scene.h"

typedef Scene9478 ZanmatoScene;
extern u8 *g_blade_mdc;

#define ZANMATO_SCENE_START zanmato_scene_start
#define BLADE_MDC g_blade_mdc
#include "shared/zanmato_scene_start.inc.c"
