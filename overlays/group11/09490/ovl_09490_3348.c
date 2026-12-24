#include "trail_scene.h"

void reels_attack_wait_done(EffectScript *arg0) {
    BounceGroup *p = &g_scene->bounce;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->state = EFFECT_SCRIPT_RUNNING;
    }
}
