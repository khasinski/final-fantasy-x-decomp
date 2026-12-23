#include "common.h"
#include "ovl_resident.h"

struct Chr;
extern struct Chr *D_01B006A8;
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
    Ch_PLightSetEnable(D_01B006A8, 0xF);
    Ch_SetCalcNorm(D_01B006A8, 1);
    return 1;
}
