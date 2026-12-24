#include "common.h"

extern void MsScreenOffset(float, float);

static __inline__ int set_screen_offset_ret(float x, float y) {
    MsScreenOffset(x, y);
    return 0;
}

void effect_clear_screen_offset(void *msg) {
    set_screen_offset_ret(0.0f, 0.0f);
}
