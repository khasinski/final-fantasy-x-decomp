#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 D_01B17DF0[];
extern u8 D_01C03DD0[];

extern void *effect_caster_weapon_get_handle(void);
extern void effect_caster_weapon_get_pos(void *);
extern void blitz_weapon_draw_mdc(void *, void *, s32);
extern float effect_target_get_ground_y(s32);
extern void effect_targets_get_center_pos(void *);
extern void effect_apply_damage(s32, s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern float vec3_distance(void *, void *);

void reels_aurochs_ball_flight_task_with_se(P8Task *arg0) {
    EffectVec pos;
    BounceFlight *obj;
    FlightScene *s;
    FinalVolley *sub;
    EffectVec *p270;
    EffectVec *p260;
    float t;
    s32 i;

    obj = arg0->arg.work;
    s = D_01B0DF78;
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
            effect_vibrate_stream_play(D_01B17DF0, 1, 2);
            effect_se_3d_play(D_01C03DD0, 0x12, p270, 0x100);
        } else {
            type = 4;
        }

        w = &obj->impact;
        particle_mgr_start(&D_01B0DEB0, w, type, 0, 0, 0, 0.4f);
        MMI_COPY_VEC_A3(&obj->impact.trans.v, p270);
        w->rot.v.y = s->yaw;
        w->trans.v.y -= 0.5f;
        particle_mgr_free(&D_01B0DEB0, &obj->moving);
        sub->completed++;
        effect_task_free(arg0);
    }
}

void reels_aurochs_throw_triple_fade(void) {
    EffectVec v0;
    EffectVec v1;
    EffectVec v2;
    EffectVec v3;
    FlightScene *s;
    FinalVolley *sub;
    void *p2730;
    BounceFlight *obj;
    P8Task *task;
    s32 i;

    s = D_01B0DF78;
    sub = &s->burst;
    p2730 = &s->objects[33];
    effect_caster_weapon_get_pos(&v0);
    v2.x = 0.0f;
    v2.y = s->yaw;
    v2.z = 0.0f;
    v2.w = 0.0f;
    v3.w = 1.0f;
    effect_targets_get_center_pos(&v1);
    v1.y = effect_target_get_ground_y(0);

    obj = sub->items;
    for (i = 0; i < 3; i++, obj++) {

        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)\n"
                         "lq       $7, 0(%3)\n"
                         "sq       $7, 0(%2)"
                         :
                         : "r"(&obj->position), "r"(&v0), "r"(&obj->motion.destination), "r"(&v1)
                         : "$7", "memory");

        switch (i) {
        case 0:
            v3.x = 0.0f;
            v3.y = -25.0f;
            v3.z = 0.0f;
            break;
        case 1:
            v3.x = 40.0f;
            v3.y = 0.0f;
            v3.z = op_random(15.0f);
            break;
        case 2:
            v3.x = -40.0f;
            v3.y = 0.0f;
            v3.z = op_random(15.0f);
            break;
        }

        vec3_add_rotated_offset(&v2, &obj->motion.destination, &v3);
        vec3_dir_to_pitch_yaw(&obj->angles, &obj->position, &obj->motion.destination);
        obj->remaining = (s32)(vec3_distance(&obj->position, &obj->motion.destination) / 10.0f);
        if (obj->remaining < 0) {
            obj->remaining = 1;
        }
        if (i == 0) {
            obj->remaining += 2;
        }
        obj->duration = obj->remaining;
        particle_mgr_start(&D_01B0DEB0, &obj->moving, 0x27, 0, 0, 0, 0.08f);
        {
            P8Vec *c0 = &obj->moving.rot;
            MMI_COPY_VEC_A3(c0, &obj->angles);
        }
        obj->target = i;
        task = effect_task_alloc(reels_aurochs_ball_flight_task_with_se);
        task->arg.work = obj;
        effect_task_enqueue(task);
    }

    sub->completed = 0;
    sub->count = 3;
    particle_mgr_free(&D_01B0DEB0, p2730);
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}
