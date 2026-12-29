#include "shared/battle/overdrive/shot_scene_resources.h"

void reels_status_wait_done(EffectScript *script) {
    TrailVolley *p = &g_scene->volley;

    if (p->count == p->completed) {
        p->finished = 1;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
