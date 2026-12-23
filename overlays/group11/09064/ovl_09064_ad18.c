#include "common.h"

extern int D_01B0A9E0;
extern int D_01B0A7B0;

static __inline__ void clamp_val(int *p, int lo, int hi) {
    int input = *p;
    int value;

    if (input >= lo) {
        value = input;
        if (value >= hi) {
            value = hi - 1;
        } else {
            *p = value;
            return;
        }
    } else {
        value = lo;
    }
    *p = value;
}

int scan_blur_layer_step(void) {
    if (D_01B0A9E0 % 5 == 0) {
        D_01B0A7B0++;
    }
    clamp_val(&D_01B0A7B0, 0, 8);
    return D_01B0A7B0 != 7;
}
