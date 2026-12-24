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
    TrailScene *scene = g_scene;
    P8PObj *w = &scene->objects[16];

    particle_mgr_start(&g_particle_mgr, w, 0x10, 0, 0, 0, 0.5f);
    MMI_COPY_VEC_A3(&w->trans, &scene->origin);
    scene->bounce.mode = 0;
    w->rot.f[1] = scene->yaw;
}

void reels_attack_hit_start(TrailFlight *flight, float *angles) {
    P8PObj *w;
    s32 idx;

    idx = MsGetSaveChrWeaponModel(effect_target_get_chr_id(-1)) - 0x4029;
    w = &flight->impact;
    particle_mgr_start(&g_particle_mgr, w, g_attack_hit_particle_ids[idx], 0, 0, particle_apply_damage, g_attack_hit_scales[idx]);
    MMI_COPY_VEC_A3(&w->trans, flight->end);
    *w->rot.f = angles[0];
    *(w->rot.f + 1) = angles[1];
    w->param.chr = effect_target_get_chr_id(flight->target);
}

void reels_attack_ball_rebound_task(P8Task *task) {
    float t;
    EffectVec prev;
    TrailFlight *obj;
    TrailScene *scene;
    BounceGroup *group;
    float *pos;
    float *vel;
    float floorY;
    float a;
    s32 alpha;

    obj = task->arg.work;
    scene = g_scene;
    group = &scene->bounce;

    if (obj->remaining > 0 && Sg_GetCurExecFrames() != 0) {
        obj->remaining--;
    }

    pos = obj->start;
    MMI_COPY_VEC_A3(&prev, pos);

    vel = obj->velocity;
    obj->velocity[1] += 0.4f;
    VU0_ADD_XYZ_INPLACE(pos, vel);

    floorY = scene->origin.v.y - 2.0f;
    if (obj->start[1] >= floorY) {
        float len;

        obj->end[1] = obj->velocity[1] * -0.75f;
        obj->end[0] = obj->velocity[0] * 0.95f;
        obj->end[2] = obj->velocity[2] * 0.95f;
        if (obj->end[1] > 0.0f) {
            obj->end[1] = 0.0f;
        }
        if (obj->direction[0] < 0.0f) {
            if (obj->end[0] < 0.0f) {
                obj->end[0] = 0.0f;
            }
        } else {
            if (obj->end[0] >= 0.0f) {
                obj->end[0] = 0.0f;
            }
        }
        if (obj->direction[2] < 0.0f) {
            if (obj->end[2] < 0.0f) {
                obj->end[2] = 0.0f;
            }
        } else {
            if (obj->end[2] >= 0.0f) {
                obj->end[2] = 0.0f;
            }
        }

        MMI_COPY_VEC_A3(vel, obj->end);

        if (obj->end[1] > 0.0f) {
            t = obj->start[1] - floorY;
            t /= obj->start[1] - prev.y;
            obj->start[0] = prev.x + (obj->start[0] - prev.x) * t;
            obj->start[2] = prev.z + (obj->start[2] - prev.z) * t;
        }
        obj->start[1] = floorY;

        VU0_LENGTH_XYZ_A3(len, vel);

        {
            t = len / obj->end[3];
            obj->angularVelocity[0] *= t;
            obj->angularVelocity[1] *= t;
        }
    }

    {
        float d = obj->angularVelocity[0];
        float *p = &obj->angles[0];
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    {
        float d = obj->angularVelocity[2];
        float *p = &obj->angles[1];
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
    blitz_weapon_draw_mdc(obj->angles, pos, alpha);

    if (obj->remaining <= 0) {
        group->completed++;
        effect_task_free(task);
    }
}

void reels_attack_ball_flight_task(P8Task *task) {
    EffectVec pos;
    EffectVec rot;
    EffectVec zero;
    TrailFlight *obj;
    TrailScene *scene;
    BounceGroup *group;
    float *end;
    float *start;
    float *angles;
    float t;
    s32 i;

    obj = task->arg.work;
    scene = g_scene;
    group = &scene->bounce;

    if (obj->remaining > 0 && Sg_GetCurExecFrames() != 0) {
        obj->remaining--;
    }

    end = obj->end;
    angles = obj->angles;
    start = obj->start;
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

    blitz_weapon_draw_mdc(angles, &pos.x, 0x80);

    if (obj->remaining <= 0) {
        float len;

        reels_attack_hit_start(obj, angles);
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
        {
            float pz = t * 6.0f;
            pos.z = -pz;
        }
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
        }

        task->top->fn = reels_attack_ball_rebound_task;
    }
}
