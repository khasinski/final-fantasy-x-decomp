#include "effect_target_table.h"
#include "paired_scene.h"
#include "resident_api.h"

extern EffectTargetTable g_targets;
extern void *effect_target_get_handle(int);
extern Scene9654 *g_scene;
extern u8 g_motion_seq[];


#define SHARED_FN zanmato_scene_cleanup
#include "zanmato_scene_cleanup.inc.c"
#undef SHARED_FN
