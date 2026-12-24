#include "trail_scene.h"

void reels_status_wait_done(EffectScript *arg0) {
    TrailVolley *p = &g_scene->volley;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->state = EFFECT_SCRIPT_RUNNING;
    }
}
