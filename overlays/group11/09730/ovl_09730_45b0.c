#include "common.h"

#include "ovl_resident.h"
struct Chr;
extern struct Chr *g_reaper_chr;
extern float g_reaper_light_offset[4];
extern int g_reaper_light3_level;
extern float g_reaper_anchor_pos[4];
extern float g_reaper_light_pos[4];
extern int g_reaper_fade_done;

extern void Sg_PLightDefine(int, float, float, float, int, int, int, int, float);
struct Chr;

#define SHARED_FN effect_plight_init_4
#define SHARED_S1 g_reaper_chr
#include "shared/func_01B01E50_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1

int reaper_plight_update(void)
{
    sceVu0AddVector(g_reaper_light_pos, g_reaper_anchor_pos, g_reaper_light_offset);
    Sg_PLightDefine(0, g_reaper_light_pos[0], g_reaper_light_pos[1], g_reaper_light_pos[2], 0xFF, 0xFF, 0xFF, 0, 1000.0f);
    Sg_PLightDefine(3, g_reaper_light_pos[0], g_reaper_light_pos[1], g_reaper_light_pos[2], g_reaper_light3_level, g_reaper_light3_level, g_reaper_light3_level, 3, 100.0f);
    return g_reaper_fade_done != 1;
}

int effect_plight_dispose_done(void)
{
    Ch_SetCalcNorm(g_reaper_chr, 0);
    Sg_PLightDispose();
    return 1;
}
