#include "p8_types.h"

extern P8Targets g_targets;
extern P8PObj g_hit_particles[];

extern float effect_target_get_yaw(s32);
extern void effect_target_get_bone_pos(s32, s32, s32, void *);

void bash_charge_orient_targets_cb(void)
{
    s32 i;
    P8PObj *s1 = g_hit_particles;

    for (i = 0; i < g_targets.count; i++, s1++) {
        float ang = effect_target_get_yaw(-1) + 3.1415927f;
        if (ang > 3.1415927f) {
            ang -= 6.2831855f;
        } else if (ang < -3.1415927f) {
            ang += 6.2831855f;
        }
        s1->rot.v.y = ang;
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
