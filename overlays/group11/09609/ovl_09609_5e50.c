#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"
#include "vu0_overlay.h"

extern u8 g_effect_oef2_data[];
extern u8 g_tex_se_oef2_data[];

extern void *effect_caster_weapon_get_handle(void);
extern void effect_caster_weapon_get_pos(void *);
extern void blitz_weapon_draw_mdc(void *, void *, s32);
extern float effect_target_get_ground_y(s32);
extern void effect_targets_get_center_pos(void *);
extern void effect_apply_damage(s32, s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern float vec3_distance(void *, void *);

void reels_aurochs_ball_flight_task_with_se(P8Task *task) {
    EffectVec pos;
    BounceFlight *obj;
    FlightScene *s;
    FinalVolley *sub;
    EffectVec *p270;
    EffectVec *p260;
    float t;
    s32 i;

    obj = task->arg.work;
    s = g_scene;
    sub = &s->burst;

    if (obj->remaining > 0) {
        obj->remaining--;
    }

    p270 = &obj->motion.destination;
    p260 = &obj->position;
    t = (float)obj->remaining / (float)obj->duration;
    for (i = 0; i < 3; i++) {
        ((float *)&pos)[i] = ((float *)p270)[i] * (1.0f - t) + ((float *)p260)[i] * t;
    }
    pos.w = 1.0f;

    blitz_weapon_draw_mdc(&obj->angles, &pos, 0x80);
    MMI_COPY_VEC_A3(&obj->moving.trans.v, &pos);

    if (obj->remaining <= 0) {
        P8PObj *w;
        s32 type;
        if (obj->target == 0) {
            type = 0x19;
            for (i = 0; i < s->current->count; i++) {
                effect_apply_damage(effect_target_get_chr_id(s->current->targets[i]), 0);
            }
            effect_vibrate_stream_play(g_effect_oef2_data, 1, 2);
            effect_se_3d_play(g_tex_se_oef2_data, 0x12, p270, 0x100);
        } else {
            type = 4;
        }

        w = &obj->impact;
        particle_mgr_start(&g_particle_mgr, w, type, 0, 0, 0, 0.4f);
        MMI_COPY_VEC_A3(&obj->impact.trans.v, p270);
        w->rot.v.y = s->yaw;
        w->trans.v.y -= 0.5f;
        particle_mgr_free(&g_particle_mgr, &obj->moving);
        sub->completed++;
        effect_task_free(task);
    }
}

void reels_aurochs_throw_triple_fade(void) {
    EffectVec startPos;
    EffectVec targetPos;
    EffectVec yawRot;
    EffectVec offset;
    FlightScene *s;
    FinalVolley *sub;
    void *p2730;
    BounceFlight *obj;
    P8Task *task;
    s32 i;

    s = g_scene;
    sub = &s->burst;
    p2730 = &s->objects[33];
    effect_caster_weapon_get_pos(&startPos);
    yawRot.x = 0.0f;
    yawRot.y = s->yaw;
    yawRot.z = 0.0f;
    yawRot.w = 0.0f;
    offset.w = 1.0f;
    effect_targets_get_center_pos(&targetPos);
    targetPos.y = effect_target_get_ground_y(0);

    obj = sub->items;
    for (i = 0; i < 3; i++, obj++) {

        OVL_COPY_VEC2_A3(&obj->position, &startPos, &obj->motion.destination, &targetPos);

        switch (i) {
        case 0:
            offset.x = 0.0f;
            offset.y = -25.0f;
            offset.z = 0.0f;
            break;
        case 1:
            offset.x = 40.0f;
            offset.y = 0.0f;
            offset.z = op_random(15.0f);
            break;
        case 2:
            offset.x = -40.0f;
            offset.y = 0.0f;
            offset.z = op_random(15.0f);
            break;
        }

        vec3_add_rotated_offset(&yawRot, &obj->motion.destination, &offset);
        vec3_dir_to_pitch_yaw(&obj->angles, &obj->position, &obj->motion.destination);
        obj->remaining = (s32)(vec3_distance(&obj->position, &obj->motion.destination) / 10.0f);
        if (obj->remaining < 0) {
            obj->remaining = 1;
        }
        if (i == 0) {
            obj->remaining += 2;
        }
        obj->duration = obj->remaining;
        particle_mgr_start(&g_particle_mgr, &obj->moving, 0x27, 0, 0, 0, 0.08f);
        {
            P8Vec *ballRot = &obj->moving.rot;
            MMI_COPY_VEC_A3(ballRot, &obj->angles);
        }
        obj->target = i;
        task = effect_task_alloc(reels_aurochs_ball_flight_task_with_se);
        task->arg.work = obj;
        effect_task_enqueue(task);
    }

    sub->completed = 0;
    sub->count = 3;
    particle_mgr_free(&g_particle_mgr, p2730);
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}
