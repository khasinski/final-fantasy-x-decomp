/* EE Battle-Effect Overlay: group 0x11, file 09438 (0x01B01F80..0x01B02384)
 * .text: 2 functions (1,028 bytes)
 */
#include "effect_script.h"
#include "common.h"
#include "scene.h"
#include "vu0.h"

extern u8 g_effect_oef2_data[];
extern u8 g_impact_sound_cmds[];
extern int g_limit_mode;
extern void shooting_star_eject_flight_task(P8Task *);

void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
void effect_sound_seq_init(void *g, void *resource, void *commands);
void effect_apply_damage(int, int);
void effect_target_set_visible_appear(int, int);
void effect_target_set_org_mtx(int idx, void *m);
float effect_target_get_yaw(int idx);
void effect_target_get_pos(int actor_idx, void *pos, int mode);
void vec3_add_rotated_offset(void *rot, void *pos, void *ofs);
void effect_target_set_shadow(int target, int on);
void effect_color_flash_start(ColorTrack *flash, int duration);
void effect_target_get_btl_pos(int idx, void *pos);
void effect_vibrate_stream_play(void *resource, int entry, int vibration);
float curve_blend_5pt(float a, float b, float c, float d, float e, float t);
void effect_target_set_pos(int idx, void *pos);

void shooting_star_impact_start(void)
{
    SceneWork_09438 *w = g_scene_work;
    float ang;
    u8 *attachment;
    ColorTrack *color;

    particle_mgr_start(&g_particle_mgr, &w->object, 0, 0, 0, 0, 0.35f);
    {
        float *dst = w->object.trans.f;
        float *src = w->target;
        MMI_COPY_VEC_A3(dst, src);
    }
    w->object.trans.f[1] = w->origin[1] - 10.0f;
    w->object.offset.f[2] = 8.0f;
    w->object.rot.f[0] = 0.25132743f;
    ang = w->yaw + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    w->object.rot.f[1] = ang;
    attachment = w->attachment;
    effect_sound_seq_init(attachment, g_effect_oef2_data, g_impact_sound_cmds);
    w->object.attachment = attachment;
    effect_apply_damage(-5, 0);
    if (g_limit_mode == 1) {
        float rot[4];
        float ofs[4];
        P8Task *t;

        effect_target_set_visible_appear(0, 1);
        effect_target_set_org_mtx(0, w->matrix);
        w->rot[0] = 0.0f;
        w->rot[1] = effect_target_get_yaw(0);
        w->rot[2] = 0.0f;
        w->rot[3] = 0.0f;
        effect_target_get_pos(0, w->pos, 0);
        w->vel[0] = 0.0f;
        w->vel[1] = -4.0f;
        w->vel[2] = 0.0f;
        w->vel[3] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = w->yaw;
        rot[2] = 0.0f;
        rot[3] = 0.0f;
        ofs[0] = 0.0f;
        ofs[1] = 0.0f;
        ofs[2] = -10.0f;
        ofs[3] = 1.0f;
        vec3_add_rotated_offset(rot, w->vel, ofs);
        w->acc[0] = w->vel[0] * 0.015f;
        w->acc[1] = 0.1f;
        w->acc[2] = w->vel[2] * 0.015f;
        w->acc[3] = 0.0f;
        w->flightFrames = 0x41;
        effect_target_set_shadow(0, 0);
        t = effect_task_alloc(shooting_star_eject_flight_task);
        t->group = 1;
        effect_task_enqueue(t);
    }
    color = &w->color;
    color->blend = 0x48;
    color->start[3] = 0x80;
    color->start[2] = 0x80;
    color->start[1] = 0x80;
    color->start[0] = 0x80;
    color->end[0] = 0x80;
    color->end[1] = 0x80;
    color->end[2] = 0x80;
    color->end[3] = 0;
    color->delay = 0;
    color->fix = 0;
    effect_color_flash_start(color, 0x14);
    effect_target_get_btl_pos(-1, w->returnPoint);
    {
        int flag = g_limit_mode;
        w->moveFrames = 0xE;
        if (flag != 0) {
            effect_vibrate_stream_play(g_effect_oef2_data, 1, 1);
        } else {
            effect_vibrate_stream_play(g_effect_oef2_data, 1, 2);
        }
    }
}

void shooting_star_return_step(EffectScript *command)
{
    float pos[4];
    SceneWork_09438 *w = g_scene_work;
    float *endPos;
    float *startPos;
    float t;
    int i;

    if (w->moveFrames > 0) {
        w->moveFrames--;
    }
    t = (float)w->moveFrames / 14.0f;
    endPos = w->returnPoint;
    startPos = w->target;
    for (i = 0; i < 3; i++) {
        float d = endPos[i] - startPos[i];
        pos[i] = startPos[i] + curve_blend_5pt(d, d * 1.05f, d * 0.5f, d * 0.1f, 0.0f, t);
    }
    effect_target_set_pos(-1, pos);
    if (w->moveFrames <= 0) {
        command->state = EFFECT_SCRIPT_RUNNING;
    }
}
