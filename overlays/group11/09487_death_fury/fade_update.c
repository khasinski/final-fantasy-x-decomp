#include "common.h"
#include "ffx/chr_shade.h"
#include "shared/battle/resident_api.h"

extern void *g_reaper_chr;
extern float g_reaper_fade_frames;
extern float g_reaper_alpha;
extern int g_hits_done;
extern int g_reaper_fade_done;

extern void death_fury_draw_glow_model(float);

#define SHARED_FN reaper_fade_update
#define SHARED_S1 g_hits_done
#define SHARED_S2 g_reaper_alpha
#define SHARED_S3 g_reaper_fade_frames
#define SHARED_S4 death_fury_draw_glow_model
#define SHARED_S5 g_reaper_fade_done
#include "families/death_magic/reaper_fade_update.inc.c"
#include "shared/battle/resident_api.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
