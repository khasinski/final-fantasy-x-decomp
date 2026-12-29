#include "scene.h"

#include "shared/battle/resident_api.h"
#include "effect_runtime.h"
extern u8 g_impact_success_sound_cmds[];
extern u8 g_impact_miss_sound_cmds[];
extern u8 effect_apply_damage_all[];

extern void *effect_target_get_handle(int);
extern void effect_target_get_bone_pos(int, int, int, void *);
extern void effect_target_get_bone_mtx_unscaled(int, int, void *);
extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern int effect_target_set_gravity(int, int);
extern float vec3_distance_xz(void *, void *);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern float bezier_eval_quad(float, float, float, float);
extern void effect_target_set_pos(int, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_color_flash_start(void *, int);

void spiral_cut_afterimage_start(void)
{
    SpiralCutScene *w = g_scene_work;

    w->afterimageId = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void spiral_cut_align_bone3_once(P8PObj *obj)
{
    float mat[16];

    effect_target_get_bone_pos(-1, 3, 0, obj->trans.f);
    effect_target_get_bone_mtx_unscaled(-1, 3, obj->basis.matrix);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, 1.5707964f);
    sceVu0MulMatrix(obj->basis.matrix, obj->basis.matrix, mat);
    obj->on_tick = 0;
}

void spiral_cut_leap_start(void)
{
    float caster_pos[4];
    float rot[4];
    float ofs[4];
    SpiralCutScene *w = g_scene_work;
    int i;
    float d;

    effect_target_get_pos(0, w->target, 3);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(-1);
    rot[2] = 0.0f;
    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = effect_target_get_width(0) + 10.0f;
    vec3_add_rotated_offset(rot, w->target, ofs);

    w->leapFramesLeft = 50;
    {
        P8PObj *obj = &w->parts[5];
        int k = 28;
        for (i = 0; i < 4; i++, obj++, k += 2) {
            float spd = (op_random(0.2f) + 1.0f) * 0.075f;
            particle_mgr_start(g_mgr, obj, 2, spd, k, 0, 0);
            obj->on_tick = spiral_cut_align_bone3_once;
            obj->mode = 2;
        }
    }

    w->savedGravity = effect_target_set_gravity(-1, 0);
    effect_target_get_pos(-1, caster_pos, 3);
    d = vec3_distance_xz(caster_pos, w->target);
    if (d > 100.0f) {
        if (d < 200.0f) {
            float t = (d - 100.0f) / 100.0f;
            w->jumpHeight = (1.0f - t) * 0.0f + t * 30.0f;
        } else {
            w->jumpHeight = 30.0f;
        }
    } else {
        w->jumpHeight = 0.0f;
    }

    effect_screen_fade_gray_start(&w->leapFade, 1.0f, 0.5f, 20, 0);
}

void spiral_cut_leap_update(void)
{
    float pos[4];
    SpiralCutScene *w = g_scene_work;
    float t;
    int i;

    if (w->leapFramesLeft > 0) {
        w->leapFramesLeft--;
    }
    t = (float)w->leapFramesLeft / 50.0f;
    for (i = 0; i < 3; i++) {
        float d = w->target[i] - w->origin[i];
        pos[i] = w->origin[i] + curve_blend_5pt(d, d * 0.9f, d * 0.65f, d * 0.3, 0.0f, t);
    }
    pos[1] = w->origin[1];
    if (w->leapFramesLeft < 23) {
        pos[1] += bezier_eval_quad(0.0f, w->jumpHeight, 0.0f, (float)w->leapFramesLeft / 23.0f);
    }
    effect_target_set_pos(-1, pos);
}

void spiral_cut_impact_start(void)
{
    SpiralCutScene *w = g_scene_work;
    int idx;
    void *tbl;
    P8PObj *obj;
    ColorTrack *p;

    if (w->success != 0) {
        idx = 0;
        tbl = g_impact_success_sound_cmds;
    } else {
        idx = 4;
        tbl = g_impact_miss_sound_cmds;
    }
    obj = &w->parts[idx];
    particle_mgr_start(g_mgr, obj, idx, 0.15f, 0, 2, effect_apply_damage_all);
    effect_target_get_pos(0, obj->trans.f, 6);
    obj->rot.v.y = w->yaw;
#ifndef FFX_EFFECT_EARLY
    if (MsGetBattleScene() == 0x018B0046) {
        obj->trans.f[1] = w->origin[1] - 0.5f;
    } else
#endif
    {
        obj->trans.f[1] -= 0.5f;
    }
    effect_sound_seq_init(&w->impactSound, g_res_data, tbl);
    obj->attachment = &w->impactSound;

    p = &w->impactFlash;
    p->start[0] = p->start[1] = p->start[2] = p->start[3] = 0x80;
    p->end[2] = p->end[1] = p->end[0] = 0x80;
    p->end[3] = 0;
    p->delay = 0;
    p->blend = 0x48;
    p->fix = 0;
    effect_color_flash_start(p, 20);
    effect_target_set_gravity(-1, w->savedGravity);
    effect_screen_fade_gray_start(&w->impactFade, 0.5f, 1.0f, 30, 35);
}

void spiral_cut_afterimage_fade(void)
{
    SpiralCutScene *w = g_scene_work;

    op_et_weapon_afterimage_fade(w->afterimageId);
    w->afterimageId = -1;
}
