#include "common.h"

#include "vector_ops.h"
#include "scene.h"

extern void blitz_ace_ball_shot_sparks_emit(void);
extern void effect_target_set_visible(s32, s32);
extern void effect_color_flash_start(void *, s32);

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

void blitz_ace_ball_shot_update(void)
{
    BlitzAceWork *w = g_scene_work;
    float t;

    if (w->ballFrames > 0) {
        blitz_ace_ball_shot_sparks_emit();
        w->ballFrames -= 1;
        t = (float)w->ballFrames / 12.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(&w->ballPosition, w->pathStart.f, w->pathEnd.f, t);

    if (w->ballFrames == 0) {
        s32 idx;
        P8PObj *hit;
        ColorTrack *f;

        particle_mgr_free(&g_particle_mgr, &w->particles[1]);
        idx = effect_target_is_flying(0) == 0 ? 4 : 3;
        hit = &w->particles[idx];
        particle_mgr_start(&g_particle_mgr, hit, idx, 0, 0, effect_apply_damage_all, 0.02f);
        copy_vec(&hit->trans, &w->pathEnd);
        hit->rot.f[1] = w->yaw;

        f = &w->flash;
        f->start[2] = 0xFF;
        f->start[1] = 0xFF;
        f->start[0] = 0xFF;
        f->start[3] = 0x80;
        f->end[0] = 0xFF;
        f->end[1] = 0xFF;
        f->end[2] = 0xFF;
        f->end[3] = 0;
        f->delay = 0;
        f->blend = 0x48;
        f->fix = 0;
        effect_color_flash_start(f, 0x14);
        effect_target_set_visible(1, 0);
        w->ballFrames -= 1;
    }
}
