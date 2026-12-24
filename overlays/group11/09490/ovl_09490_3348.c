#include "trail_scene.h"

void reels_attack_wait_done(EffectScript *script) {
    BounceGroup *p = &g_scene->bounce;

    if (p->count == p->completed) {
        p->finished = 1;
        script->state = EFFECT_SCRIPT_RUNNING;
    }
}
