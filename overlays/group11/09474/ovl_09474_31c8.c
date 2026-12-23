#include "common.h"

extern u8 *D_01B0A480;

void yojimbo_summon_gate_rise_step(void) {
    *(float *)(D_01B0A480 + 0xCC4) -= 5.0f;
}
