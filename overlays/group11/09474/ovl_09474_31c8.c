#include "common.h"

extern u8 *g_scene;

void yojimbo_summon_gate_rise_step(void) {
    *(float *)(g_scene + 0xCC4) -= 5.0f;
}
