#include "common.h"

#include "ovl_resident.h"
struct Chr;
extern struct Chr *D_01B006A8;
extern float D_01B007C0[4];
extern int D_01B007D0;
extern float D_01B009D0[4];
extern float D_01B00AA0[4];
extern int D_01B00AB4;

extern void func_0010DB58(int, float, float, float, int, int, int, int, float);
struct Chr;

#define SHARED_FN func_01B01E50
#define SHARED_S1 D_01B006A8
#include "shared/func_01B01E50_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1

int func_01B01F58(void)
{
    func_002DD020(D_01B00AA0, D_01B009D0, D_01B007C0);
    func_0010DB58(0, D_01B00AA0[0], D_01B00AA0[1], D_01B00AA0[2], 0xFF, 0xFF, 0xFF, 0, 1000.0f);
    func_0010DB58(3, D_01B00AA0[0], D_01B00AA0[1], D_01B00AA0[2], D_01B007D0, D_01B007D0, D_01B007D0, 3, 100.0f);
    return D_01B00AB4 != 1;
}

int func_01B02000(void)
{
    Ch_SetCalcNorm(D_01B006A8, 0);
    func_0010D720();
    return 1;
}
