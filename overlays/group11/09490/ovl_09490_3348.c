#include "trail_scene.h"

void func_01B03348(EffectScript *arg0) {
    BounceGroup *p = &D_01B0B398->bounce;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->state = EFFECT_SCRIPT_RUNNING;
    }
}
