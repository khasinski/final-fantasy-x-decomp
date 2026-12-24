#include "effect_target_table.h"
#include "paired_scene.h"
#include "ovl_resident.h"

extern EffectTargetTable g_targets;
extern void *effect_target_get_handle(int);
extern Scene9654 *g_scene;
extern u8 g_motion_seq[];


#define SHARED_FN zanmato_scene_cleanup
#include "shared/func_01B05FF0_09478.inc.c"
#undef SHARED_FN
