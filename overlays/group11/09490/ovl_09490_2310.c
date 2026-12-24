#include "trail_scene.h"

void reels_elem_wait_done(EffectScript *arg0) {
    TrailGroup *p = &g_scene->group;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->state = EFFECT_SCRIPT_RUNNING;
    }
}
