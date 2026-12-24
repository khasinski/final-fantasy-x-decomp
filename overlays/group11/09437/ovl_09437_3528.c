#include "p8_motion.h"
#include "common.h"

#include "vector_ops.h"
#include "externs.h"
extern const P8MotCmd g_landing_motion_cmds[];
extern P8Motion g_caster_motion_seq;

extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern s32 particle_mgr_start(void *, void *, s32, s32, s32, s32, float);

static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

static inline void lerp_vec(void *dst, float *a, float *b, float t) {
    float v[4];
    float u = 1.0f - t;
    s32 i;
    for (i = 0; i < 3; i++) {
        v[i] = b[i] * u + a[i] * t;
    }
    v[3] = 1.0f;
    copy_vec(dst, v);
}

void blitz_ace_backflip_return_update(void)
{
    u8 *s0 = g_scene_work;

    if (*(s32 *)(s0 + 0x1F2C) > 0) {
        float t;
        *(s32 *)(s0 + 0x1F2C) -= 1;
        t = (float)(*(s32 *)(s0 + 0x1F2C)) / 20.0f;
        lerp_vec(s0 + 0x1BA0, (float *)(s0 + 0x1C30), (float *)(s0 + 0x1C10), t);
        wrap_angle((float *)(s0 + 0x1B94), 0.31415927f);
        effect_target_make_scale_rot_mtx(-1, s0 + 0x1B50, s0 + 0x1B90);

        if (*(s32 *)(s0 + 0x1F2C) == 0) {
            effect_target_set_org_mtx(-1, 0);
            effect_motion_seq_init(-1, &g_caster_motion_seq, g_landing_motion_cmds);
            particle_mgr_start(g_particle_mgr, s0, 0, 0, 0, 0, 0.02f);
            copy_vec(s0 + 0xD0, s0 + 0x1C10);
            *(float *)(s0 + 0xC4) = *(float *)(s0 + 0x1F10);
            *(float *)(s0 + 0xD4) -= 0.5f;
            effect_screen_fade_gray_start(s0 + 0x1E10, 30, 0, 0.5f, 1.0f);
        }
    }
}
