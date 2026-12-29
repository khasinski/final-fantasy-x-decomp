#include "common.h"
#include "shared/yojimbo_scene.h"

void yojimbo_summon_gate_rise_step(void) {
    g_scene->gatePosition.f[1] -= 5.0f;
}
