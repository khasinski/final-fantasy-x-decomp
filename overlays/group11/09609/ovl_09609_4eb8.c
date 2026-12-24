#include "p8_motion.h"
#include "scene.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
extern s32 g_attack_hit_particle_ids[];
extern float g_attack_hit_scales[];
extern const P8MotCmd g_ball_return_motion_cmds[];
extern void particle_apply_damage(P8PObj *);
extern P8Motion g_caster_motion_seq;
extern u8 g_effect_oef2_data[];
extern u8 g_tex_se_oef2_data[];

extern s32 MsGetSaveChrWeaponModel(s32);
extern void blitz_weapon_draw_mdc(void *, void *, s32);
extern void effect_target_get_opt_pos(s32, s32, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern float bezier_eval_quad(float, float, float, float);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void effect_color_flash_start(void *, s32);

void reels_attack_aura_start(void) {
    ReelsScene *scene = g_scene;
    P8PObj *w = &scene->objects[13];
    P8Vec *dst;
    P8Vec *src;

    particle_mgr_start(&g_particle_mgr, w, 0xD, 0, 0, 0, 0.5f);
    dst = &w->trans;
    src = &scene->origin;
    MMI_COPY_VEC_A3(dst, src);
    scene->bounce.mode = 0;
    w->rot.v.y = scene->yaw;
}

void reels_attack_hit_start_with_se(TrailFlight *ball, float *angles) {
    P8PObj *w;
    s32 idx;
    s32 se;

    idx = MsGetSaveChrWeaponModel(effect_target_get_chr_id(-1)) - 0x4029;
    w = &ball->impact;
    particle_mgr_start(&g_particle_mgr, w, g_attack_hit_particle_ids[idx], 0, 0, particle_apply_damage, g_attack_hit_scales[idx]);
    MMI_COPY_VEC_A3(&w->trans, ball->end);
    *w->rot.f = angles[0];
    *(w->rot.f + 1) = angles[1];
    w->param.chr = effect_target_get_chr_id(ball->target);

    if (g_scene->bounce.mode == 0) {
        se = 0xD;
        effect_vibrate_stream_play(g_effect_oef2_data, 1, 0);
    } else {
        se = 0xB;
        effect_vibrate_stream_play(g_effect_oef2_data, 1, 1);
    }
    effect_se_3d_play(g_tex_se_oef2_data, se, &w->trans, 0x100);
}

#define REELS_REBOUND_TASK reels_attack_ball_rebound_task_ungated
#define REELS_FRAME_RUNS 1
#include "../../reels_attack_rebound.inc.c"

void reels_attack_ball_return_task(P8Task *task) {
    EffectVec pos;
    TrailFlight *obj;
    BounceGroup *group;
    float t;
    s32 i;

    obj = task->arg.work;
    group = &g_scene->bounce;

    if (obj->remaining > 0) {
        obj->remaining--;
        if (obj->remaining == 8) {
            effect_motion_seq_init(-1, &g_caster_motion_seq, g_ball_return_motion_cmds);
            group->delay = 0x1F;
        }
        if (obj->remaining == 0) {
            effect_caster_weapon_show();
        }
    }

    {
        float *dst = &pos.x;
        float *from = obj->end;
        float *to = obj->start;
        t = (float)obj->remaining / (float)obj->duration;
        for (i = 0; i < 3; i++) {
            *dst++ = *to++ * (1.0f - t) + *from++ * t;
        }
    }

    pos.y = bezier_eval_quad(obj->start[1], obj->start[1] - 15.0f, obj->end[1], t);
    pos.w = 1.0f;

    if (obj->remaining <= 0) {
        group->delay--;
        effect_target_get_opt_pos(-1, 5, &pos);
    }

    if (obj->remaining > 0) {
        blitz_weapon_draw_mdc(obj->angles, &pos, 0x80);
    }

    if (obj->remaining <= 0 && group->delay <= 0) {
        group->completed++;
        effect_task_free(task);
    }
}

void reels_attack_ball_flight_task_with_return(P8Task *task) {
    EffectVec pos;
    EffectVec rot;
    EffectVec zero;
    TrailFlight *obj;
    ReelsScene *scene;
    BounceGroup *group;
    float *end;
    float *start;
    float *angles;
    float t;
    s32 i;

    obj = task->arg.work;
    scene = g_scene;
    group = &scene->bounce;

    if (obj->remaining > 0) {
        obj->remaining--;
    }

    end = obj->end;
    start = obj->start;
    angles = obj->angles;
    {
        float *dst = &pos.x;
        float *from = start;
        float *to = end;
        t = (float)obj->remaining / (float)obj->duration;
        for (i = 0; i < 3; i++) {
            *dst++ = *to++ * (1.0f - t) + *from++ * t;
        }
    }
    pos.w = 1.0f;

    blitz_weapon_draw_mdc(angles, &pos, 0x80);

    if (obj->remaining <= 0) {
        reels_attack_hit_start_with_se(obj, angles);

        if (group->mode == 1) {
            ColorTrack *flash = &scene->flash;
            flash->blend = 0x48;
            flash->start[3] = 0x80;
            flash->start[2] = 0x80;
            flash->start[1] = 0x80;
            flash->start[0] = 0x80;
            flash->end[0] = 0x80;
            flash->end[1] = 0x80;
            flash->end[2] = 0x80;
            flash->end[3] = 0;
            flash->delay = 0;
            flash->fix = 0;
            effect_color_flash_start(flash, 0x14);
            obj->remaining = obj->duration = obj->duration + 8;
            effect_target_get_opt_pos(-1, 0xB, start);
            task->top->fn = reels_attack_ball_return_task;
        } else {
            float len;

            MMI_COPY_VEC_A3(start, &pos);

            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            zero.w = 1.0f;
            MMI_COPY_VEC_A3(obj->velocity, &zero);

            pos.x = op_random(1.0f);
            pos.y = -(op_random(1.0f) + 3.0f);
            t = op_random(0.2f) + 0.1f;
            if (t < 0.05f && t > -0.05f) {
                t = 0.1f;
            }
            pos.z = -(t * 10.0f);
            pos.w = 1.0f;
            vec3_add_rotated_offset(angles, obj->velocity, &pos);
            vec3_dir_to_pitch_yaw(&rot, &zero, &pos);

            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -0.7f;
            pos.w = 1.0f;
            MMI_COPY_VEC_A3(obj->direction, &zero);
            vec3_add_rotated_offset(&rot, obj->direction, &pos);

            MMI_COPY_VEC_A3(end, obj->velocity);

            VU0_LENGTH_XYZ_A3(len, obj->velocity);
            obj->end[3] = len;

            obj->angularVelocity[0] = (op_random(0.1f) + 0.05f) * 3.1415927f;
            obj->angularVelocity[1] = -(op_random_p(0.1f) + 0.05f) * 3.1415927f;
            obj->angularVelocity[2] = 0.0f;
            obj->remaining = 0x28;
            task->top->fn = reels_attack_ball_rebound_task_ungated;
        }
    }
}
