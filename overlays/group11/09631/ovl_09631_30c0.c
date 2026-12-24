#include "scene.h"

#include "vector_ops.h"
#include "ovl_resident.h"
static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern float bezier_eval_quad(float, float, float, float);
extern void effect_get_saved_back_color(void *);
extern void bahamut_summon_back_color_lerp_start(void *, s32);
extern void effect_screen_fade_gray_start(void *, s32, s32, float, float);
extern void effect_set_map_draw_group2(s32);
extern void effect_task_free(void *);

void bahamut_summon_lit_descent_step(void) {
    DarkBahamutWork *w = g_scene_work;
    float mtx[4][4];
    float vec[4];
    float t;
    float light_level;
    s32 cnt;

    wrap_angle(&w->angles[1], 0.031415928f);

    effect_target_make_scale_rot_mtx(-1, w->model, w->angles);

    {
        FadeActor *sub = &w->actors[6];
        sub->position[1] += 8.333333f;
        cnt = --w->set.state;
        sub = &w->actors[7];
        sub->position[1] += 8.333333f;
    }
    w->position[1] += 8.333333f;

    if (cnt == 0) {
        sceVu0UnitMatrix(mtx);
        sceVu0RotMatrixY(mtx, mtx, op_random(3.1415927f));
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = op_random_p(10.0f) + 30.0f;
        vec[3] = 1.0f;
        sceVu0ApplyMatrix(vec, mtx, vec);
        w->set.state = 40;
        w->lightPositions[0][0] = w->position[0] + vec[0];
        w->lightPositions[0][1] = w->position[1] + 50.0f;
        w->lightPositions[0][2] = w->position[2] + vec[2];
        w->lightPositions[0][3] = 20.0f;
    }

    t = (float)w->set.state / 40.0f;
    w->lightPositions[0][1] = (w->position[1] - 100.0f) * (1.0f - t) + (w->position[1] + 100.0f) * t;
    light_level = bezier_eval_quad(0.0f, 1.0f, 0.0f, t);
    w->lightColors[0][2] = light_level;
    w->lightColors[0][1] = light_level;
    w->lightColors[0][0] = light_level;

    Sg_SetFocus(0, rand() % 0x8000);
    Sg_SetFocus(1, rand() % 0x8000);
}

void bahamut_summon_restore_bg_and_fade(void) {
    u8 buf[16];
    DarkBahamutWork *w = g_scene_work;

    effect_get_saved_back_color(buf);
    bahamut_summon_back_color_lerp_start(buf, 20);
    effect_screen_fade_gray_start(&w->fade, 20, 0, 0.0f, 1.0f);
    effect_set_map_draw_group2(0);
}

void bahamut_summon_stop_aux_task(void) {
    DarkBahamutWork *w = g_scene_work;

    if (w->set.drawTask != 0) {
        effect_task_free(w->set.drawTask);
        w->set.drawTask = 0;
    }
}
