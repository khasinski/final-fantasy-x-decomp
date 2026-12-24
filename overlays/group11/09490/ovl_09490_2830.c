#include "trail_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern s32 g_attack_hit_particle_ids[];
extern float g_attack_hit_scales[];
extern void particle_apply_damage(P8PObj *);

extern s32 MsGetSaveChrWeaponModel(s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);

void reels_attack_aura_start(void) {
    TrailScene *s = g_scene;
    P8PObj *w = &s->objects[16];

    particle_mgr_start(&g_particle_mgr, w, 0x10, 0, 0, 0, 0.5f);
    MMI_COPY_VEC_A3(&w->trans, &s->origin);
    s->bounce.mode = 0;
    w->rot.f[1] = s->yaw;
}

void reels_attack_hit_start(BounceFlight *flight, float *angles) {
    P8PObj *w;
    s32 idx;

    idx = MsGetSaveChrWeaponModel(effect_target_get_chr_id(-1)) - 0x4029;
    w = &flight->impact;
    particle_mgr_start(&g_particle_mgr, w, g_attack_hit_particle_ids[idx], 0, 0, particle_apply_damage, g_attack_hit_scales[idx]);
    MMI_COPY_VEC_A3(&w->trans, &flight->motion.destination);
    *w->rot.f = angles[0];
    *(w->rot.f + 1) = angles[1];
    w->param.chr = effect_target_get_chr_id(flight->target);
}

void reels_attack_ball_rebound_task(P8Task *task) {
    float t;
    EffectVec prev;
    BounceFlight *obj;
    TrailScene *s;
    BounceGroup *sub;
    EffectVec *pos;
    EffectVec *vel;
    float floorY;
    float a;
    s32 alpha;

    obj = task->arg.work;
    s = g_scene;
    sub = &s->bounce;

    if (obj->remaining > 0 && Sg_GetCurExecFrames() != 0) {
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
            t /= obj->position.y - prev.y;
            obj->position.x = prev.x + (obj->position.x - prev.x) * t;
            obj->position.z = prev.z + (obj->position.z - prev.z) * t;
        }
        obj->position.y = floorY;

        VU0_LENGTH_XYZ_A3(len, vel);

        {
            t = len / obj->motion.rebound.w;
            obj->angularVelocity.x *= t;
            obj->angularVelocity.y *= t;
        }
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
    blitz_weapon_draw_mdc(&obj->angles.x, &pos->x, alpha);

    if (obj->remaining <= 0) {
        sub->completed++;
        effect_task_free(task);
    }
}

void reels_attack_ball_flight_task(P8Task *task) {
    EffectVec pos;
    EffectVec rot;
    EffectVec zero;
    BounceFlight *obj;
    TrailScene *s;
    BounceGroup *sub;
    EffectVec *v270;
    EffectVec *v260;
    EffectVec *anglesPtr;
    float t;
    s32 i;

    obj = task->arg.work;
    s = g_scene;
    sub = &s->bounce;

    if (obj->remaining > 0 && Sg_GetCurExecFrames() != 0) {
        obj->remaining--;
    }

    v270 = &obj->motion.destination;
    anglesPtr = &obj->angles;
    v260 = &obj->position;
    {
        float *dst = &pos.x;
        float *from = &v260->x;
        float *to = &v270->x;
        t = (float)obj->remaining / (float)obj->duration;
        for (i = 0; i < 3; i++) {
            *dst++ = *to++ * (1.0f - t) + *from++ * t;
        }
    }
    pos.w = 1.0f;

    blitz_weapon_draw_mdc(&anglesPtr->x, &pos.x, 0x80);

    if (obj->remaining <= 0) {
        float len;

        reels_attack_hit_start(obj, &anglesPtr->x);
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
        {
            float pz = t * 6.0f;
            pos.z = -pz;
        }
        pos.w = 1.0f;
        vec3_add_rotated_offset(anglesPtr, &obj->velocity, &pos);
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

        if (sub->mode == 1) {
            ColorTrack *flash = &s->flash;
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
        }

        task->top->fn = reels_attack_ball_rebound_task;
    }
}
