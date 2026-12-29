#include "particle_part_scene.h"
#include "shared/battle/effect_api.h"

extern PartScene9348 *g_scene_work;


void ifrit_summon_emblem_lift_cb(P8PObj *particle) {
    if (particle->frame >= 84) {
        PartScene9348 *s = g_scene_work;
        effect_target_get_ground_y(0);
        s->liftVelocity += 0.038f;
        particle->trans.v.y += s->liftVelocity;
    }
}
