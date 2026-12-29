/* Effect 09654 (Zanmato, short version of 09478): init of the scene. It starts two scripts, one for motions and
 * drawing, one for the camera. The caster cuts once with a sword that is loaded as a prop. Each target is split into
 * two meshes, one of which rises and turns, and both fade out; if one target cannot be sliced, all stay whole and a
 * white flash is shown instead. Each target takes its damage 55 frames after the cut. */
#include "shared/battle/attack/paired_scene.h"

typedef Scene9654 ZanmatoScene;

#define ZANMATO_SCENE_START zanmato_short_scene_start
#include "group11/09478_zanmato/zanmato_scene_start.inc.c"
