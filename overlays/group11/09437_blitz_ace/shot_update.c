#include "common.h"

#include "shared/math/effect_interpolation.h"
#include "shared/blitz_ace_scene.h"

extern void blitz_ace_ball_shot_sparks_emit(void);
extern void effect_target_set_visible(s32, s32);
extern void effect_color_flash_start(void *, s32);

void blitz_ace_ball_shot_update(void)
{
    BlitzAceWork *w = g_scene_work;
    float t;

    if (w->pathFrames > 0) {
        blitz_ace_ball_shot_sparks_emit();
        w->pathFrames -= 1;
        t = (float)w->pathFrames / 12.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(&w->ballPosition, w->pathStart.f, w->pathEnd.f, t);

    if (w->pathFrames == 0) {
        s32 idx;
        P8PObj *hit;
        ColorTrack *f;

        particle_mgr_free(&g_particle_mgr, &w->particles[1]);
        idx = effect_target_is_flying(0) == 0 ? 4 : 3;
        hit = &w->particles[idx];
        particle_mgr_start(&g_particle_mgr, hit, idx, 0.02f, 0, 0, effect_apply_damage_all);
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
        w->pathFrames -= 1;
    }
}
