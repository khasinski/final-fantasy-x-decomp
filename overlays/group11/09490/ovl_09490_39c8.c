#include "trail_scene.h"

void func_01B039C8(EffectScript *arg0) {
    TrailBurst *p = &D_01B0B398->burst;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->state = EFFECT_SCRIPT_RUNNING;
    }
}
