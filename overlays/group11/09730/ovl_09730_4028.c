#include "common.h"
#include "ffx/chr_shade.h"
#include "ovl_resident.h"

extern void *g_reaper_chr;
extern float D_01B00754;
extern float g_reaper_alpha;
extern int g_hits_done;
extern int g_reaper_fade_done;

extern void death_fury_draw_glow_model(float);

#define SHARED_FN reaper_fade_update
#define SHARED_S1 g_hits_done
#define SHARED_S2 g_reaper_alpha
#define SHARED_S3 D_01B00754
#define SHARED_S4 death_fury_draw_glow_model
#define SHARED_S5 g_reaper_fade_done
#include "shared/func_01B04110_09487.inc.c"
#include "ovl_resident.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
