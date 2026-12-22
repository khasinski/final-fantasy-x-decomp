#include "common.h"

struct Chr;
extern struct Chr *func_01B048D0(s32);
extern float Ch_GetThicknessBtl(struct Chr *chr);
extern float Ch_GetScaleZ(struct Chr *);

float func_01B04DF8(s32 arg0) {
    struct Chr *x = func_01B048D0(arg0);

    return Ch_GetThicknessBtl(x) * Ch_GetScaleZ(x);
}
