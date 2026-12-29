#include "common.h"
#include "shared/battle/resident_api.h"

extern float g_reaper_light_pos[4];
extern float g_reaper_pos[4];
extern float g_reaper_light_offset[4];
extern int g_reaper_light3_level;
extern int g_reaper_fade_done;

void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);

int reaper_plight_update(void)
{
    sceVu0AddVector(g_reaper_light_pos, g_reaper_pos, g_reaper_light_offset);
    Sg_PLightDefine(0, g_reaper_light_pos[0], g_reaper_light_pos[1], g_reaper_light_pos[2], 1000.0f, 0xFF, 0xFF, 0xFF, 0);
    Sg_PLightDefine(3, g_reaper_light_pos[0], g_reaper_light_pos[1], g_reaper_light_pos[2], 100.0f, g_reaper_light3_level, g_reaper_light3_level, g_reaper_light3_level, 3);
    return g_reaper_fade_done != 1;
}
