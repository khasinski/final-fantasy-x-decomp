#include "common.h"
#include "externs.h"


u16 effect_controller_get_hist(s32 i) {
    return D_01B12E90[i];
}

u16 effect_controller_get_rept_hist(s32 i) {
    return D_01B12E98[i];
}

u16 effect_controller_get_trig_hist(s32 i) {
    return D_01B12EA0[i];
}
