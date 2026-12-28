#include "common.h"

extern int g_scan_blur_tt_scene;
extern int g_blur_stop_layer;

static __inline__ void clamp_val(int *p, int lo, int hi) {
    int input = *p;
    int value;

    if (input >= lo) {
        value = input;
        if (value >= hi) {
            value = hi - 1;
        }
#ifndef FFX_EFFECT_JP
        else {
            *p = value;
            return;
        }
#endif
    } else {
        value = lo;
    }
    *p = value;
}

int scan_blur_layer_step(void) {
    if (g_scan_blur_tt_scene % 5 == 0) {
        g_blur_stop_layer++;
    }
    clamp_val(&g_blur_stop_layer, 0, 8);
    return g_blur_stop_layer != 7;
}
