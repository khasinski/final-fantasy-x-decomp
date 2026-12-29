#include "common.h"
#include "ffx/chr_shade.h"
#include "shared/battle/resident_api.h"

extern void *g_reaper_chr;
extern float g_reaper_fade_frames;
extern float g_reaper_alpha;
extern int g_hits_done;
extern int g_reaper_fade_done;

extern void death_fury_draw_glow_model(float);

#include "families/death_magic/reaper_fade_update.inc.c"
#include "shared/battle/resident_api.h"
