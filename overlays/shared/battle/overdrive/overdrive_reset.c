#include "common.h"

extern s32 g_limit_draw_hook_id;

void effect_overdrive_slot_reset(void) {
    g_limit_draw_hook_id = -1;
}
