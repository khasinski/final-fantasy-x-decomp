#include "shared/battle/overdrive/shot_scene_resources.h"

void reels_aurochs_wait_done(EffectScript *script) {
    TrailBurst *p = &g_scene->burst;

    if (p->count == p->completed) {
        p->finished = 1;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
