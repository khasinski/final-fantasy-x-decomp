#include "trail_scene.h"

void reels_elem_wait_done(EffectScript *script) {
    TrailGroup *p = &g_scene->group;

    if (p->count == p->completed) {
        p->finished = 1;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
