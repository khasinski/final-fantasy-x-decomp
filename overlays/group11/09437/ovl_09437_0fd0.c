#include "common.h"

extern s32 D_01B0A5FC;

void effect_overdrive_slot_reset(void) {
    D_01B0A5FC = -1;
}
