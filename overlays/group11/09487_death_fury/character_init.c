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

#define SHARED_FN reaper_chr_init
#define SHARED_S1 g_reaper_fade_done
#define SHARED_S2 g_reaper_anchor_scale
#define SHARED_S3 g_reaper_scale
#define SHARED_S4 g_reaper_anchor_rot
#define SHARED_S5 effect_sys_motion_seq_init
#define SHARED_S6 g_reaper_motion_seq
#define SHARED_S7 g_reaper_motion_cmds
#include "families/death_magic/reaper_character_init.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
