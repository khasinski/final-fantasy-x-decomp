#include "trail_scene.h"

void func_01B02800(EffectScript *arg0) {
    TrailVolley *p = &D_01B0B398->volley;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->state = EFFECT_SCRIPT_RUNNING;
    }
}
