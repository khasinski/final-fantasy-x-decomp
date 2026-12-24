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
    FlightScene *s = g_scene;
    P8PObj *w = &s->objects[13];
    P8Vec *dst;
    P8Vec *src;
    u8 *hi;

    particle_mgr_start(&g_particle_mgr, w, 0xD, 0, 0, 0, 0.5f);
    dst = &w->trans;
    src = &s->origin;
    MMI_COPY_VEC_A3(dst, src);
    hi = (u8 *)s + 0x8000;
    *(s32 *)(hi + (((u8 *)&s->bounce.mode - (u8 *)s) - 0x8000)) = 0;
    w->rot.v.y = *(float *)(hi + (((u8 *)&s->yaw - (u8 *)s) - 0x8000));
}

void reels_attack_hit_start_with_se(BounceFlight *arg0, float *arg1) {
    P8PObj *w;
    s32 idx;
    s32 se;

    idx = MsGetSaveChrWeaponModel(effect_target_get_chr_id(-1)) - 0x4029;
    w = &arg0->impact;
    particle_mgr_start(&g_particle_mgr, w, g_attack_hit_particle_ids[idx], 0, 0, particle_apply_damage, g_attack_hit_scales[idx]);
    MMI_COPY_VEC_A3(&w->trans, &arg0->motion.destination);
    *w->rot.f = arg1[0];
    *(w->rot.f + 1) = arg1[1];
    w->param.chr = effect_target_get_chr_id(arg0->target);

    if (g_scene->bounce.mode == 0) {
        se = 0xD;
        effect_vibrate_stream_play(g_effect_oef2_data, 1, 0);
    } else {
        se = 0xB;
        effect_vibrate_stream_play(g_effect_oef2_data, 1, 1);
    }
    effect_se_3d_play(g_tex_se_oef2_data, se, &w->trans, 0x100);
}

void reels_attack_ball_rebound_task_ungated(P8Task *arg0) {
    float t;
    EffectVec prev;
    BounceFlight *obj;
    FlightScene *s;
    BounceGroup *sub;
    EffectVec *pos;
    EffectVec *vel;
    float floorY;
    float a;
    s32 alpha;

    obj = arg0->arg.work;
    s = g_scene;
    sub = &s->bounce;

    if (obj->remaining > 0) {
        obj->remaining--;
    }

    pos = &obj->position;
    MMI_COPY_VEC_A3(&prev, pos);

    vel = &obj->velocity;
    obj->velocity.y += 0.4f;
    VU0_ADD_XYZ_INPLACE(pos, vel);

    floorY = s->origin.v.y - 2.0f;
    if (obj->position.y >= floorY) {
        float len;

        obj->motion.rebound.y = obj->velocity.y * -0.75f;
        obj->motion.rebound.x = obj->velocity.x * 0.95f;
        obj->motion.rebound.z = obj->velocity.z * 0.95f;
        if (obj->motion.rebound.y > 0.0f) {
            obj->motion.rebound.y = 0.0f;
        }
        if (obj->direction.x < 0.0f) {
            if (obj->motion.rebound.x < 0.0f) {
                obj->motion.rebound.x = 0.0f;
            }
        } else {
            if (obj->motion.rebound.x >= 0.0f) {
                obj->motion.rebound.x = 0.0f;
            }
        }
        if (obj->direction.z < 0.0f) {
            if (obj->motion.rebound.z < 0.0f) {
                obj->motion.rebound.z = 0.0f;
            }
        } else {
            if (obj->motion.rebound.z >= 0.0f) {
                obj->motion.rebound.z = 0.0f;
            }
        }

        MMI_COPY_VEC_A3(vel, &obj->motion.rebound);

        if (obj->motion.rebound.y > 0.0f) {
            t = obj->position.y - floorY;
            t /= (obj->position.y - prev.y);
            obj->position.x = prev.x + (obj->position.x - prev.x) * t;
            obj->position.z = prev.z + (obj->position.z - prev.z) * t;
        }
        obj->position.y = floorY;

        VU0_LENGTH_XYZ_A3(len, vel);

        t = len / obj->motion.rebound.w;
        obj->angularVelocity.x *= t;
        obj->angularVelocity.y *= t;
    }

    {
        float d = obj->angularVelocity.x;
        float *p = &obj->angles.x;
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    {
        float d = obj->angularVelocity.z;
        float *p = &obj->angles.y;
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    alpha = 0x80;
    if (obj->remaining < 20) {
        alpha = (obj->remaining * 0x80) / 20;
    }
    blitz_weapon_draw_mdc(&obj->angles, pos, alpha);

    if (obj->remaining <= 0) {
        sub->completed++;
        effect_task_free(arg0);
    }
}

void reels_attack_ball_return_task(P8Task *arg0) {
    EffectVec pos;
    BounceFlight *obj;
    BounceGroup *sub;
    float t;
    s32 i;

    obj = arg0->arg.work;
    sub = &g_scene->bounce;

    if (obj->remaining > 0) {
        obj->remaining--;
        if (obj->remaining == 8) {
            effect_motion_seq_init(-1, &g_caster_motion_seq, g_ball_return_motion_cmds);
            sub->delay = 0x1F;
        }
        if (obj->remaining == 0) {
            effect_caster_weapon_show();
        }
    }

    {
        float *dst = &pos.x;
        float *p1 = &obj->motion.destination.x;
        float *p0 = &obj->position.x;
        t = (float)obj->remaining / (float)obj->duration;
        for (i = 0; i < 3; i++) {
            *dst++ = *p0++ * (1.0f - t) + *p1++ * t;
        }
    }

    pos.y = bezier_eval_quad(obj->position.y, obj->position.y - 15.0f, obj->motion.destination.y, t);
    pos.w = 1.0f;

    if (obj->remaining <= 0) {
        sub->delay--;
        effect_target_get_opt_pos(-1, 5, &pos);
    }

    if (obj->remaining > 0) {
        blitz_weapon_draw_mdc(&obj->angles, &pos, 0x80);
    }

    if (obj->remaining <= 0 && sub->delay <= 0) {
        sub->completed++;
        effect_task_free(arg0);
    }
}

void reels_attack_ball_flight_task_with_return(P8Task *arg0) {
    EffectVec pos;
    EffectVec rot;
    EffectVec zero;
    BounceFlight *obj;
    FlightScene *s;
    BounceGroup *sub;
    EffectVec *v270;
    EffectVec *v260;
    EffectVec *v280;
    float t;
    s32 i;

    obj = arg0->arg.work;
    s = g_scene;
    sub = &s->bounce;

    if (obj->remaining > 0) {
        obj->remaining--;
    }

    v270 = &obj->motion.destination;
    v260 = &obj->position;
    v280 = &obj->angles;
    {
        float *dst = &pos.x;
        float *p1 = &v260->x;
        float *p0 = &v270->x;
        t = (float)obj->remaining / (float)obj->duration;
        for (i = 0; i < 3; i++) {
            *dst++ = *p0++ * (1.0f - t) + *p1++ * t;
        }
    }
    pos.w = 1.0f;

    blitz_weapon_draw_mdc(v280, &pos, 0x80);

    if (obj->remaining <= 0) {
        reels_attack_hit_start_with_se(obj, &v280->x);

        if (sub->mode == 1) {
            TrailFlash *sub2 = &s->flash;
            sub2->drawArgs[0] = 0x48;
            sub2->startColor.rgba[3] = 0x80;
            sub2->startColor.rgba[2] = 0x80;
            sub2->startColor.rgba[1] = 0x80;
            sub2->startColor.rgba[0] = 0x80;
            sub2->endColor.rgba[0] = 0x80;
            sub2->endColor.rgba[1] = 0x80;
            sub2->endColor.rgba[2] = 0x80;
            sub2->endColor.rgba[3] = 0;
            sub2->delay = 0;
            sub2->drawArgs[1] = 0;
            effect_color_flash_start(sub2, 0x14);
            obj->remaining = obj->duration = obj->duration + 8;
            effect_target_get_opt_pos(-1, 0xB, v260);
            arg0->top->fn = reels_attack_ball_return_task;
        } else {
            float len;

            MMI_COPY_VEC_A3(v260, &pos);

            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            zero.w = 1.0f;
            MMI_COPY_VEC_A3(&obj->velocity, &zero);

            pos.x = op_random(1.0f);
            pos.y = -(op_random(1.0f) + 3.0f);
            t = op_random(0.2f) + 0.1f;
            if (t < 0.05f && t > -0.05f) {
                t = 0.1f;
            }
            pos.z = -(t * 10.0f);
            pos.w = 1.0f;
            vec3_add_rotated_offset(v280, &obj->velocity, &pos);
            vec3_dir_to_pitch_yaw(&rot, &zero, &pos);

            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -0.7f;
            pos.w = 1.0f;
            MMI_COPY_VEC_A3(&obj->direction, &zero);
            vec3_add_rotated_offset(&rot, &obj->direction, &pos);

            MMI_COPY_VEC_A3(v270, &obj->velocity);

            VU0_LENGTH_XYZ_A3(len, &obj->velocity);
            obj->motion.rebound.w = len;

            obj->angularVelocity.x = (op_random(0.1f) + 0.05f) * 3.1415927f;
            obj->angularVelocity.y = -(op_random_p(0.1f) + 0.05f) * 3.1415927f;
            obj->angularVelocity.z = 0.0f;
            obj->remaining = 0x28;
            arg0->top->fn = reels_attack_ball_rebound_task_ungated;
        }
    }
}
