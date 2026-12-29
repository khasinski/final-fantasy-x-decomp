#include "common.h"
#include "shared/draw/packet/packet_state.h"


u16 effect_controller_get_hist(s32 i) {
    return g_pad_held[i];
}

u16 effect_controller_get_rept_hist(s32 i) {
    return g_pad_rept[i];
}

u16 effect_controller_get_trig_hist(s32 i) {
    return g_pad_trig[i];
}
