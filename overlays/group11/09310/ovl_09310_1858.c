#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    int w00;
    int count;
} Info510_09310_1858;

typedef struct {
    u8 pad00[0x30];
    float pos[4];
    float rot[4];
    float base[4];
    float ang[4];
    float off[4];
    float speed;
    int timer;
    u8 pad88[0x08];
} Elem90_09310_1858;

extern Info510_09310_1858 g_targets;
extern Elem90_09310_1858 g_target_spins[];


static inline void wrap_angle(float *p, float d)
{
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

int blender_spin_targets_step(void)
{
    float m0[16];
    float m1[16];
    float tmp[4];
    Elem90_09310_1858 *e;
    int i;

    if (g_target_spin_delay_frames > 0) {
        g_target_spin_delay_frames--;
        return 0;
    }

    if (g_target_spin_frames_left > 0) {
        g_target_spin_frames_left--;
    }
    if (g_target_spin_frames_left == 0) {
        return 1;
    }

    e = g_target_spins;
    sceVu0UnitMatrix(m1);

    for (i = 0; i < g_targets.count; i++, e++) {
        if (e->timer > 0) {
            e->timer--;
            e->speed += 0.012566372f;
        }

        wrap_angle(&e->rot[2], e->speed);
        wrap_angle(&e->ang[2], e->speed);

        if (g_target_spin_frames_left >= 31) {
            e->off[2] += 1.5f;
        } else {
            e->off[2] += ((float)g_target_spin_frames_left / 30.0f) * 1.5f;
        }

        sceVu0RotMatrixZ(m0, m1, e->ang[2]);
        sceVu0RotMatrixX(m0, m0, e->ang[0]);
        sceVu0RotMatrixY(m0, m0, e->ang[1]);
        sceVu0ApplyMatrix(tmp, m0, e->off);
        effect_target_make_scale_rot_mtx(i, e, e->rot);
        e->pos[0] = e->base[0] + tmp[0];
        e->pos[1] = e->base[1] + tmp[1];
        e->pos[2] = e->base[2] + tmp[2];
    }

    return 0;
}
