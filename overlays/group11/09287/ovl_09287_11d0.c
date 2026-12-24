#include "common.h"

typedef struct {
    s32 w00;
    s32 count;
} Hdr618;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float vecD0[4];
    u8 padE0[0x8];
    float fE8;
    u8 padEC[0x2C];
    s32 w118;
    u8 pad11C[0x14];
} Obj130_09287_11d0;

extern Hdr618 g_targets;
extern Obj130_09287_11d0 g_hit_particles[];

extern float effect_target_get_yaw(s32);
extern void effect_target_get_bone_pos(s32, s32, s32, void *);

void bash_charge_orient_targets_cb(void)
{
    s32 i;
    Obj130_09287_11d0 *s1 = g_hit_particles;

    for (i = 0; i < g_targets.count; i++, s1++) {
        float ang = effect_target_get_yaw(-1) + 3.1415927f;
        if (ang > 3.1415927f) {
            ang -= 6.2831855f;
        } else if (ang < -3.1415927f) {
            ang += 6.2831855f;
        }
        s1->fC4 = ang;
    }
}

void bash_charge_attach_bone6_cb(Obj130_09287_11d0 *s0)
{
    if (s0->w118 == 0) {
        effect_target_get_bone_pos(-1, 6, 0, s0->vecD0);
        s0->fC4 = effect_target_get_yaw(-1);
        s0->fE8 = -30.0f;
    }
}
