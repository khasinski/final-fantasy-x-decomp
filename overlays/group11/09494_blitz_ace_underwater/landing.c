#include "common.h"

#include "shared/math/effect_interpolation.h"
#include "scene.h"

extern u8 g_return_blend_curve[];
extern u8 g_return_pitch_curve[];

extern float float_table_sample_smooth(float, void *, s32, s32);
extern float angle_table_sample_smooth(float, void *, s32, s32);

void blitz_ace_uw_landing_start(void) {
    BlitzAceWork *w = g_scene_work;

    copy_vec(&w->casterPosition, &w->origin);
    effect_screen_fade_gray_start(&w->fades[1], 30, 60, 0.5f, 1.0f);
}

void blitz_ace_uw_return_start(void) {
    BlitzAceWork *w = g_scene_work;

    copy_vec(&w->pathStart, &w->casterPosition);
    w->pathStart.f[1] = w->origin.f[1] - 80.0f;
    wrap_angle(&w->casterRotation.f[0], 3.1415927f);
    w->returnFrames = 60;
}

void blitz_ace_uw_return_update(void) {
    BlitzAceWork *w = g_scene_work;

    if (w->returnFrames > 0) {
        float t;
        float a;
        w->returnFrames--;
        t = (float)w->returnFrames / 60.0f;
        t = float_table_sample_smooth(t * 8.0f, g_return_blend_curve, 8, 1);
        lerp_vec(&w->casterPosition, w->pathStart.f, w->origin.f, t);
        a = (float)w->returnFrames / 60.0f;
        a = angle_table_sample_smooth(a * 12.0f, g_return_pitch_curve, 12, 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        w->casterRotation.f[0] = a;
        effect_target_make_scale_rot_mtx(-1, &w->casterMatrix, &w->casterRotation);
        if (w->returnFrames == 0) {
            effect_screen_fade_gray_start(&w->fades[1], 30, 0, 0.5f, 1.0f);
        }
    }
}
