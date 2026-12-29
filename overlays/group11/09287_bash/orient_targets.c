#include "shared/battle/effect_types.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"

extern P8Targets g_targets;
extern P8PObj g_hit_particles[];


void bash_charge_orient_targets_cb(P8PObj *obj)
{
    s32 i;
    P8PObj *particle = g_hit_particles;

    (void)obj;

    for (i = 0; i < g_targets.count; i++, particle++) {
        particle->rot.v.y = wrapped_angle(effect_target_get_yaw(-1) + 3.1415927f);
    }
}

void bash_charge_attach_bone6_cb(P8PObj *s0)
{
    if (s0->frame == 0) {
        effect_target_get_bone_pos(-1, 6, 0, s0->trans.f);
        s0->rot.v.y = effect_target_get_yaw(-1);
        s0->offset.v.z = -30.0f;
    }
}
