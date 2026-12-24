#include "p8_motion.h"
#include "common.h"

#include "vector_ops.h"
#include "scene.h"
extern const P8MotCmd g_landing_motion_cmds[];
extern P8Motion g_caster_motion_seq;

extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);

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
    BlitzAceWork *w = g_scene_work;

    if (w->flipFrames > 0) {
        float t;
        w->flipFrames -= 1;
        t = (float)w->flipFrames / 20.0f;
        lerp_vec(&w->casterPosition, w->pathStart.f, w->origin.f, t);
        wrap_angle(&w->casterRotation.f[1], 0.31415927f);
        effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);

        if (w->flipFrames == 0) {
            effect_target_set_org_mtx(-1, 0);
            effect_motion_seq_init(-1, &g_caster_motion_seq, g_landing_motion_cmds);
            particle_mgr_start(&g_particle_mgr, &w->particles[0], 0, 0, 0, 0, 0.02f);
            copy_vec(&w->particles[0].trans, &w->origin);
            w->particles[0].rot.f[1] = w->yaw;
            w->particles[0].trans.f[1] -= 0.5f;
            effect_screen_fade_gray_start(&w->fades[1], 30, 0, 0.5f, 1.0f);
        }
    }
}
