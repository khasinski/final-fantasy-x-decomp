#include "particle_part_scene.h"

extern PartScene9348 *D_01B0AB88;

extern void effect_target_get_ground_y(s32);

void func_01B022B8(P8PObj *a0) {
    if (a0->frame >= 84) {
        PartScene9348 *s = D_01B0AB88;
        effect_target_get_ground_y(0);
        s->liftVelocity += 0.038f;
        a0->trans.v.y += s->liftVelocity;
    }
}
