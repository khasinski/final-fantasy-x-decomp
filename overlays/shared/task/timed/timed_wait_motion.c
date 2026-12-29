/* Shared 09142 (0x01B02AD0..0x01B02B8C) & 09395 (0x01B035A0..0x01B0365C). */
#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;

#include "timed_effect_motion_ready.inc.c"
