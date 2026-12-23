#include "trail_scene.h"

void reels_aurochs_wait_done(EffectScript *arg0) {
    TrailBurst *p = &g_scene->burst;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->state = EFFECT_SCRIPT_RUNNING;
    }
}
