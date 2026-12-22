#include "trail_scene.h"

void func_01B02310(EffectScript *arg0) {
    TrailGroup *p = &D_01B0B398->group;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->state = EFFECT_SCRIPT_RUNNING;
    }
}
