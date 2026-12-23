#include "common.h"

#include "ovl_resident.h"
struct Chr;
extern struct Chr *D_01B006A8;
extern float D_01B007C0[4];
extern int D_01B007D0;
extern float D_01B009D0[4];
extern float D_01B00AA0[4];
extern int D_01B00AB4;

extern void Sg_PLightDefine(int, float, float, float, int, int, int, int, float);
struct Chr;

#define SHARED_FN effect_plight_init_4
#define SHARED_S1 D_01B006A8
#include "shared/func_01B01E50_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1

int reaper_plight_update(void)
{
    sceVu0AddVector(D_01B00AA0, D_01B009D0, D_01B007C0);
    Sg_PLightDefine(0, D_01B00AA0[0], D_01B00AA0[1], D_01B00AA0[2], 0xFF, 0xFF, 0xFF, 0, 1000.0f);
    Sg_PLightDefine(3, D_01B00AA0[0], D_01B00AA0[1], D_01B00AA0[2], D_01B007D0, D_01B007D0, D_01B007D0, 3, 100.0f);
    return D_01B00AB4 != 1;
}

int effect_plight_dispose_done(void)
{
    Ch_SetCalcNorm(D_01B006A8, 0);
    Sg_PLightDispose();
    return 1;
}
