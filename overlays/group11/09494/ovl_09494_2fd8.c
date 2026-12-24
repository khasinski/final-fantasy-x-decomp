#include "common.h"

#include "vector_ops.h"
#include "scene.h"

extern void blitz_ace_ball_shot_sparks_emit(void);
extern void effect_color_flash_start(ColorTrack *, int);
extern void effect_target_set_visible(int, int);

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
    BlitzAceUwWork *w = g_scene_work;
    float t;

    if (w->pathFrames > 0) {
        blitz_ace_ball_shot_sparks_emit();
        w->pathFrames--;
        t = (float)w->pathFrames / 12.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(&w->ballPosition, w->pathStart.f, w->pathEnd.f, t);

    if (w->pathFrames == 0) {
        P8PObj *hit = &w->particles[3];
        ColorTrack *flash;

        particle_mgr_free(&g_particle_mgr, &w->particles[1]);
        particle_mgr_start(&g_particle_mgr, hit, 3, 0, 0, effect_apply_damage_all, 0.02f);
        copy_vec(&hit->trans, &w->pathEnd);
        hit->rot.f[1] = w->yaw;
        flash = &w->flash;
        flash->start[2] = 0xFF;
        flash->start[1] = 0xFF;
        flash->start[0] = 0xFF;
        flash->start[3] = 0x80;
        flash->end[0] = 0xFF;
        flash->end[1] = 0xFF;
        flash->end[2] = 0xFF;
        flash->end[3] = 0;
        flash->delay = 0;
        flash->blend = 0x48;
        flash->fix = 0;
        effect_color_flash_start(flash, 20);
        effect_target_set_visible(1, 0);
        w->pathFrames--;
    }
}
