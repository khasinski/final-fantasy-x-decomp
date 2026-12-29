#include "common.h"

#include "shared/battle/resident_api.h"
extern struct Chr *g_reaper_chr;
extern u8 g_reaper_motion_cmds;
extern float g_reaper_scale;
extern float g_reaper_anchor_rot[4];
extern float g_reaper_anchor_scale[4];
extern int g_reaper_fade_done;
extern u8 g_reaper_motion_seq;

extern void effect_sys_motion_seq_init(void *, void *, struct Chr *);
struct Chr;

#define SHARED_REAPER_SCALE g_reaper_anchor_scale
#define SHARED_REAPER_ROTATION g_reaper_anchor_rot
#include "families/death_magic/reaper_character_init.inc.c"
#undef SHARED_REAPER_SCALE
#undef SHARED_REAPER_ROTATION
