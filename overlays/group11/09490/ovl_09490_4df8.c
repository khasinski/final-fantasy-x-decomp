#include "common.h"

struct Chr;
extern struct Chr *func_01B048D0(s32);
extern float func_001109E0(struct Chr *chr);
extern float func_001107D0(struct Chr *);

float func_01B04DF8(s32 arg0) {
    struct Chr *x = func_01B048D0(arg0);

    return func_001109E0(x) * func_001107D0(x);
}
