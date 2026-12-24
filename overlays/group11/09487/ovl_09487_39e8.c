#include "common.h"

#include "ovl_resident.h"
#include "../../types/Elem3900.h"

extern int g_target_count;
extern u8 *g_target_ids;
extern int g_effect_id;
extern int g_hit_target_count;
extern int g_hit_started_count;


#define SHARED_FN reaper_targets_init
#include "shared/func_01B03900_09487.inc.c"
#undef SHARED_FN
