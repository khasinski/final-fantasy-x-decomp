#include "shared/target/effect_target_table.h"
#include "shared/battle/attack/paired_scene.h"
#include "shared/battle/resident_api.h"

extern EffectTargetTable g_targets;
extern void *effect_target_get_handle(int);
extern Scene9478 *g_scene;
extern u8 g_motion_seq[];


#define SHARED_FN zanmato_scene_cleanup
#include "shared/zanmato_scene_cleanup.inc.c"
#undef SHARED_FN
