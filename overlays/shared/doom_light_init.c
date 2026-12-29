#include "common.h"
#include "shared/battle/resident_api.h"

struct Chr;
extern struct Chr *g_reaper_chr;
extern void Sg_PLightAllocate(int);
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
extern s32 Ch_SetCalcNorm(struct Chr *chr, s32 v);

int effect_plight_init_4(void)
{
    Sg_PLightAllocate(4);
    Sg_PLightDefine(0, 0.0f, 0.0f, 0.0f, 100.0f, 0xFF, 0xFF, 0xFF, 0);
    Sg_PLightDefine(1, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 1);
    Sg_PLightDefine(2, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 2);
    Sg_PLightDefine(3, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 3);
    Ch_PLightSetEnable(g_reaper_chr, 0xF);
    Ch_SetCalcNorm(g_reaper_chr, 1);
    return 1;
}
