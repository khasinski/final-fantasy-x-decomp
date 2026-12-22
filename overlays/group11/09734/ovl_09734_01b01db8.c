#include "common.h"
#include "ovl_resident.h"

extern int D_01B006A8;
extern void Sg_PLightAllocate(int);
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
struct Chr;
struct Chr;
extern s32 Ch_SetCalcNorm(struct Chr *chr, s32 v);

int func_01B01DB8(void)
{
    Sg_PLightAllocate(4);
    Sg_PLightDefine(0, 0.0f, 0.0f, 0.0f, 100.0f, 0xFF, 0xFF, 0xFF, 0);
    Sg_PLightDefine(1, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 1);
    Sg_PLightDefine(2, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 2);
    Sg_PLightDefine(3, 0.0f, 0.0f, 0.0f, 100.0f, 1, 1, 1, 3);
    Ch_PLightSetEnable((struct Chr *)D_01B006A8, 0xF);
    Ch_SetCalcNorm((struct Chr *)D_01B006A8, 1);
    return 1;
}
