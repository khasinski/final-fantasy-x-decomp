#include "common.h"
#include "shared/battle/resident_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;

#define SHARED_FN geosgano_ready_poll
#include "shared/task/timed/timed_effect_ready_ungated.inc.c"
#undef SHARED_FN
