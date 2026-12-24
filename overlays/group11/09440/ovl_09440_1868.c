#include "p8_motion.h"
/* EE Battle-Effect Overlay: group 0x11, file 09440 (0x01B01868..0x01B0227C)
 * .text: 15 functions (2,580 bytes)
 */
#include "effect_script.h"
#include "common.h"
#include "paths.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0.h"
extern void *g_shape_packet_ptr;
extern void *g_shape_packet_buf;
extern u8 *g_ppp_packet_buf;
extern int g_caster_motion_seq_done;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern u8 g_sake_spray_sound_cmds[];
extern void effect_apply_damage_all(P8PObj *);

void shape_draw_work_reset(void);
int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
void effect_task_free(void *task);
int particle_mgr_update(void *manager, void *packet);
void effect_target_get_pos(int idx, void *pos, int mode);
float effect_target_get_yaw(int idx);
void effect_overdrive_slot_reset(void);
void *effect_target_get_handle(int idx);
void effect_vibrate_stream_play(void *resource, int entry, int vibration);
void effect_se_play(void *resource, int sound, int pan, int volumeScale);
void effect_sound_seq_init(void *sequence, void *resource, void *commands);
void *effect_target_get_weapon_handle(int idx, int hand);
float Ch_GetDataScale(void *chr);
void effect_color_flash_start(void *flash, int duration);
float curve_blend_5pt(float a, float b, float c, float d, float e, float t);
float float_table_sample_smooth(float t, void *table, int count, int stride);
float vec3_distance(void *a, void *b);
void vec3_dir_to_pitch_yaw(void *angles, void *from, void *to);
void animated_trail_draw(void *trail, void *basis, void *position);
void particle_mgr_free(void *manager, void *object);

void effect_clear_pause(void);

void banishing_blade_script_task(void *task)
{
    EffectWork *w = g_scene_work;
    int r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    if (Sg_GetPause() == 0) {
        int motionDone = effect_motion_seq_update(&g_caster_motion_seq);
        if (r != 0 && motionDone != 0) {
            w->ready = 1;
            effect_clear_pause();
            effect_task_free(task);
        }
    }
}

void banishing_blade_particle_task(void)
{
    EffectWork *w = g_scene_work;
    int r;

    if (Sg_GetPause() == 0) {
        r = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    } else {
        r = 0;
    }
    if (r == 1 && w->ready == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void banishing_blade_init_state(void)
{
    EffectWork *w = g_scene_work;

    effect_target_get_pos(-1, w->origin, 0);
    w->angle = effect_target_get_yaw(-1);
    w->ready = 0;
    w->characterKey = -1;
    g_caster_motion_seq_done = 1;
    effect_overdrive_slot_reset();
}

void effect_clear_pause(void)
{
    Sg_SetPause(0);
}

void banishing_blade_afterimage_start(void)
{
    EffectWork *w = g_scene_work;

    w->characterKey = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void banishing_blade_afterimage_fade(void)
{
    EffectWork *w = g_scene_work;

    op_et_weapon_afterimage_fade(w->characterKey);
    w->characterKey = -1;
}

void banishing_blade_play_sake_se(void)
{
    int seId;

    if (g_limit_mode != 0) {
        effect_vibrate_stream_play(g_effect_oef2_data, 0, 1);
        seId = 3;
    } else {
        effect_vibrate_stream_play(g_effect_oef2_data, 0, 2);
        seId = 1;
    }
    effect_se_play(g_effect_oef2_data, seId, 0x40, 0x100);
}

void banishing_blade_play_slash_se(void)
{
    int seId;

    if (g_limit_mode != 0) {
        seId = 4;
    } else {
        seId = 2;
    }
    effect_se_play(g_effect_oef2_data, seId, 0x40, 0x100);
}

void banishing_blade_sake_spray_start(void)
{
    EffectWork *w = g_scene_work;

    if (g_limit_mode != 0) {
        P8PObj *object = &w->objects[6];
        float ang;
        P8SoundSequence *soundSeq;

        particle_mgr_start(&g_particle_mgr, object, 6, 0, 0, 0, 0.2f);
        {
            float *dst = object->trans.f;
            float *src = w->origin;
            MMI_COPY_VEC_A3(dst, src);
        }
        object->trans.f[1] -= 14.8f;
        object->offset.f[0] = 0.5f;
        object->offset.f[2] = -4.8f;
        object->rot.f[0] = -0.47123894f;
        ang = w->angle + 0.3455752f;
        if (ang > 3.1415927f) {
            ang -= 6.2831855f;
        } else if (ang < -3.1415927f) {
            ang += 6.2831855f;
        }
        object->rot.f[1] = ang;
        soundSeq = &w->sakeSound.sound;
        effect_sound_seq_init(soundSeq, g_effect_oef2_data, g_sake_spray_sound_cmds);
        object->attachment = soundSeq;
    }
}

void banishing_blade_track_sword_bone1(P8PObj *obj)
{
    float boneMtx[4][4];
    float rotMtx[4][4];
    void *weapon;
    float sc;

    weapon = effect_target_get_weapon_handle(-1, 0);
    Ch_ElemGetMatrix(weapon, 1, boneMtx);
    sc = 1000.0f / Ch_GetDataScale(weapon);
    sceVu0ScaleVectorXYZ(boneMtx[0], boneMtx[0], sc);
    sceVu0ScaleVectorXYZ(boneMtx[1], boneMtx[1], sc);
    sceVu0ScaleVectorXYZ(boneMtx[2], boneMtx[2], sc);
    sceVu0UnitMatrix(rotMtx);
    sceVu0RotMatrixZ(rotMtx, rotMtx, 1.5707964f);
    sceVu0MulMatrix(obj->basis.matrix, boneMtx, rotMtx);
    Ch_OptposGet(weapon, 0xE, obj->trans.f);
}

void banishing_blade_sword_fade_tick(P8PObj *obj)
{
    int c = obj->param.countdown - 1;
    int v;

    obj->param.countdown = c;
    v = (c << 12) / 30;
    obj->channels[3] = v;
    obj->channels[2] = v;
    obj->channels[1] = v;
    obj->channels[0] = v;
    if (c == 0) {
        obj->on_tick = 0;
    }
}

void banishing_blade_sword_fade_start(P8PObj *obj)
{
    obj->param.countdown = 0x1E;
    obj->on_tick = banishing_blade_sword_fade_tick;
}

void banishing_blade_sword_glow_start(void)
{
    EffectWork *w = g_scene_work;
    int idx;
    P8PObj *object;

    if (g_limit_mode != 0) {
        idx = 8;
        effect_screen_fade_gray_start(&w->tracks[0], 1.0f, 0.7f, 0x28, 0);
    } else {
        idx = 7;
    }
    object = &w->objects[idx];
    particle_mgr_start(&g_particle_mgr, object, idx, 0, 0x9B, banishing_blade_sword_fade_start, 0.02f);
    object->rot.f[1] = w->angle;
    object->on_tick = banishing_blade_track_sword_bone1;
    object->mode = 2;
}

void banishing_blade_slash_wave_start(void)
{
    EffectWork *w = g_scene_work;
    P8PObj *object = &w->objects[9];
    float ang;
    ColorTrack *flash;

    particle_mgr_start(&g_particle_mgr, object, 9, 0, 0, 0, 0.08f);
    {
        float *dst = object->trans.f;
        float *src = w->origin;
        MMI_COPY_VEC_A3(dst, src);
    }
    object->trans.f[1] -= 0.5f;
    object->offset.f[2] = -20.0f;
    ang = w->angle - 0.31415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    object->rot.f[1] = ang;
    flash = &w->flash;
    flash->start[0] = 0x80;
    flash->start[1] = 0x40;
    flash->start[2] = 0x40;
    flash->start[3] = 0x80;
    flash->end[0] = 0x80;
    flash->end[1] = 0x40;
    flash->end[2] = 0x40;
    flash->end[3] = 0;
    flash->delay = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 0x14);
    if (g_limit_mode != 0) {
        P8Fade *track = &w->tracks[1];
        effect_screen_fade_gray_start(track, 0.7f, 0.6f, 0x28, 0);
        track->end[0] = 0.7f;
    }
}

void banishing_blade_path_task(P8Task *task)
{
    float m[4][4];
    float pos[4];
    CurvedPath *path = task->arg.work;

    if (path->spline.delay > 0) {
        path->spline.delay--;
        return;
    }
    if (path->spline.frames > 0) {
        path->spline.frames--;
    }
    if (path->spline.frames >= 0) {
        float t = curve_blend_5pt(6.0f, 2.0f, 1.5f, 4.0f, 0.0f, (float)path->spline.frames / 50.0f);
        pos[0] = float_table_sample_smooth(t, &path->startCopy[0], 7, 4);
        pos[1] = float_table_sample_smooth(t, &path->startCopy[1], 7, 4);
        pos[2] = float_table_sample_smooth(t, &path->startCopy[2], 7, 4);
        if (path->spline.mode == 2) {
            if (vec3_distance(path->moving.trans.f, pos) > 0.0f) {
                vec3_dir_to_pitch_yaw(path->moving.rot.f, path->moving.trans.f, pos);
            }
        }
        MMI_COPY_VEC_A3(path->moving.trans.f, pos);
    } else {
        if (path->trail.steps < 2) {
            effect_task_free(task);
            return;
        }
        path->trail.steps -= 2;
        MMI_COPY_VEC_A3(pos, path->moving.trans.f);
    }
    if (path->spline.mode == 2) {
        sceVu0UnitMatrix(m);
        m[0][0] = m[1][1] = m[2][2] = 0.1f;
        animated_trail_draw(&path->trail, m, pos);
    }
    if (path->spline.frames == 0) {
        int effectId;
        P8PObjFn cb;
        P8PObj *impact;

        particle_mgr_free(&g_particle_mgr, &path->moving);
        switch (path->spline.mode) {
        case 0:
            effectId = 4;
            break;
        case 1:
            effectId = 5;
            break;
        default:
            effectId = 3;
            break;
        }
        cb = (path->spline.center == 1) ? effect_apply_damage_all : 0;
        impact = &path->impact;
        particle_mgr_start(&g_particle_mgr, impact, effectId, 0, 0, cb, 0.05f);
        impact->rot.f[1] = path->moving.rot.f[1];
        {
            float *dst = path->impact.trans.f;
            MMI_COPY_VEC_A3(dst, pos);
        }
        if (path->spline.mode != 2) {
            effect_task_free(task);
        } else {
            path->spline.frames = -1;
        }
    }
}
