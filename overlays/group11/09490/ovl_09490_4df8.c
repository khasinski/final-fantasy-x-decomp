#include "common.h"

extern s32 func_01B048D0(s32);
struct Chr;
extern float Ch_GetThicknessBtl(struct Chr *chr);
extern float Ch_GetScaleZ(s32);

float func_01B04DF8(s32 arg0) {
    s32 x = func_01B048D0(arg0);

    return Ch_GetThicknessBtl((struct Chr *)x) * Ch_GetScaleZ(x);
}
