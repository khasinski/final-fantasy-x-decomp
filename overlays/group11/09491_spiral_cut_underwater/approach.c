#include "common.h"
#include "shared/math/vector_ops.h"

#include "shared/battle/resident_api.h"
#include "target_pose.h"
#include "group11/09434_spiral_cut/spiral_cut_scene.h"

extern u8 g_impact_success_sound_cmds[];
extern u8 g_impact_miss_sound_cmds[];
extern void effect_apply_damage_all(P8PObj *);

extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void *effect_target_get_handle(int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern void effect_target_set_pos(int, void *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_color_flash_start(ColorTrack *, int);

void spiral_cut_uw_approach_start(void)
{
    float rotation[4];
    float offset[4];
    SpiralCutWork *w = g_scene_work;

    effect_target_get_pos(0, &w->approach, 0);
    rotation[0] = 0.0f;
    rotation[1] = effect_target_get_yaw(-1);
    rotation[2] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = effect_target_get_width(0) + 3.0f;
    vec3_add_rotated_offset(rotation, &w->approach, offset);

    copy_vec(&w->pathStart, &w->origin);
    copy_vec(&w->pathEnd, &w->approach);
    w->pathFrames = w->pathDuration = 30;
    w->afterimage = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
    effect_screen_fade_gray_start(&w->fades[0], 1.0f, 0.5f, 20, 0);
}

void spiral_cut_uw_move_update(void)
{
    float pos[4];
    SpiralCutWork *w = g_scene_work;
    float t;
    int i;

    if (w->pathFrames > 0) {
        w->pathFrames--;
    }
    t = (float)w->pathFrames / (float)w->pathDuration;
    for (i = 0; i < 3; i++) {
        float d = w->pathEnd.f[i] - w->pathStart.f[i];
        pos[i] = w->pathStart.f[i] + curve_blend_5pt(d, d * 0.9f, d * 0.2f, d * 0.05f, 0.0f, t);
    }
    effect_target_set_pos(-1, pos);
}

void spiral_cut_uw_impact_start(void)
{
    SpiralCutWork *w = g_scene_work;
    int idx;
    u8 *soundCmds;
    P8PObj *obj;
    ColorTrack *flash;

    if (w->success != 0) {
        idx = 1;
        soundCmds = g_impact_success_sound_cmds;
    } else {
        idx = 3;
        soundCmds = g_impact_miss_sound_cmds;
    }
    obj = &w->particles[idx];
    particle_mgr_start(&g_mgr, obj, idx, 0.15f, 0, 2, effect_apply_damage_all);
    effect_target_get_pos(0, &obj->trans, 4);
    obj->rot.f[1] = w->yaw;
    effect_sound_seq_init(&w->hitSound, g_res_data, soundCmds);
    obj->attachment = &w->hitSound;

    flash = &w->flash;
    flash->start[0] = flash->start[1] = flash->start[2] = flash->start[3] = 0x80;
    flash->end[2] = flash->end[1] = flash->end[0] = 0x80;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 20);
    effect_screen_fade_gray_start(&w->fades[1], 0.5f, 1.0f, 30, 35);
}

void spiral_cut_uw_return_start(void)
{
    SpiralCutWork *w = g_scene_work;

    copy_vec(&w->pathStart, &w->approach);
    copy_vec(&w->pathEnd, &w->origin);
    w->pathFrames = w->pathDuration = 30;
}

void spiral_cut_afterimage_fade(void)
{
    SpiralCutWork *w = g_scene_work;

    op_et_weapon_afterimage_fade(w->afterimage);
    w->afterimage = -1;
}
