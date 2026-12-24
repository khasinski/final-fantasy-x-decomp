#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 g_effect_oef2_data[];
extern u8 g_tex_se_oef2_data[];

void effect_caster_weapon_sync_pobj_pos(P8PObj *);
void effect_caster_weapon_get_pos(void *a0);
void blitz_weapon_draw_mdc_underwater(void *a0, void *a1, s32 a2);
void *effect_target_get_chr_id(u32 a0);
void effect_apply_damage(void *a0, s32 a1);
void effect_vibrate_stream_play(void *a0, s32 a1, s32 a2);
void effect_se_3d_play(void *a0, s32 a1, void *a2, s32 a3);
void effect_targets_get_center_pos(void *a0);
void vec3_add_rotated_offset(void *a0, void *a1, void *a2);
void vec3_dir_to_pitch_yaw(void *a0, void *a1, void *a2);
float vec3_distance(void *a0, void *a1);
void effect_caster_weapon_hide(void);
void *effect_caster_weapon_get_handle(void);
float op_random(float f);

void reels_attack_aura_free(void)
{
    particle_mgr_free(&g_particle_mgr, &g_scene->items[15]);
}

void reels_aurochs_charge_start(void)
{
    Scene9688 *base = g_scene;
    P8PppMgr *dbe0;
    P8PObj *w = &base->items[5];

    dbe0 = &g_particle_mgr;
    particle_mgr_start(dbe0, w, 5, 0, 0, 0, 0.4f);
    copy_vec(base->items[5].trans.f, base->origin);
    {
        float fneg5 = -5.0f;
        float f008;
        float y;
        f008 = 0.08f;
        y = base->heading;
        w->offset.v.z = fneg5;
        w->rot.v.y = y;
        w = &base->items[32];
        particle_mgr_start(dbe0, w, 32, 0, 0, 0, f008);
    }
    w->rot.v.y = base->heading;
    w->on_tick = effect_caster_weapon_sync_pobj_pos;
}

void reels_aurochs_ground_aura_start_underwater(void)
{
    Scene9688 *base = g_scene;
    P8PObj *w = &base->items[16];

    particle_mgr_start(&g_particle_mgr, w, 16, 0, 0, 0, 0.2f);
    copy_vec(base->items[16].trans.f, base->origin);
    w->rot.v.y = base->heading;
    w->offset.v.z = -18.0f;
    w->trans.v.y += 5.0f;
}

void reels_aurochs_throw_flash_start(void)
{
    Scene9688 *base = g_scene;
    P8PObj *w = &base->items[2];

    particle_mgr_start(&g_particle_mgr, w, 2, 0, 0, 0, 0.1f);
    effect_caster_weapon_get_pos(base->items[2].trans.f);
    w->rot.v.x = 0.031415928f;
    w->rot.v.y = base->heading;
    w->offset.v.y = 4.0f;
}

void reels_aurochs_ball_flight_task_underwater(P8Task *task)
{
    float pos[4];
    SceneMotion *sub = task->arg.work;
    Scene9688 *base = g_scene;
    FinalGroup *group = &base->aurochs;
    s32 rem;
    float t;
    float omt;
    s32 i;
    void *position;

    rem = sub->remaining;
    if (rem > 0) {
        rem--;
        sub->remaining = rem;
    }

    t = (float)rem / (float)sub->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        pos[i] = sub->end[i] * omt + sub->start[i] * t;
    }
    pos[3] = 1.0f;
    {
        float *rotation = sub->rotation;
        position = &sub->object.trans.q;
        blitz_weapon_draw_mdc_underwater(rotation, pos, 128);
    }
    MMI_COPY_VEC_A3(position, pos);

    if (sub->remaining <= 0) {
        P8PObj *w;
        if (sub->target == 0) {
            for (i = 0; i < base->cur_slot->count; i++) {
                effect_apply_damage(effect_target_get_chr_id(base->cur_slot->targets[i]), 0);
            }
            effect_vibrate_stream_play(g_effect_oef2_data, 1, 2);
            effect_se_3d_play(g_tex_se_oef2_data, 18, sub->end, 256);
        }
        w = &sub->impact;
        particle_mgr_start(&g_particle_mgr, w, 4, 0, 0, 0, 0.4f);
        MMI_COPY_VEC_A3(&w->trans.q, sub->end);
        w->rot.v.y = base->heading;
        w->trans.v.y -= 0.5f;
        particle_mgr_free(&g_particle_mgr, &sub->object);
        {
            FinalGroup *ab = group;
            ab->completed += 1;
        }
        effect_task_free(task);
    }
}

void reels_aurochs_throw_triple_underwater(void)
{
    float start_pos[4];
    float target_pos[4];
    float yaw_rot[4];
    float offset[4];
    Scene9688 *base = g_scene;
    FinalGroup *group = &base->aurochs;
    SceneMotion *sub = group->entries;
    s32 i;

    effect_caster_weapon_get_pos(start_pos);
    yaw_rot[0] = 0.0f;
    yaw_rot[1] = base->heading;
    yaw_rot[2] = 0.0f;
    yaw_rot[3] = 0.0f;
    offset[3] = 1.0f;
    effect_targets_get_center_pos(target_pos);

    for (i = 0; i < 3; i++, sub++) {
        MMI_COPY_VEC_A3(sub->start, start_pos);
        MMI_COPY_VEC_A3(sub->end, target_pos);
        switch (i) {
        case 0:
            offset[0] = 0.0f;
            offset[1] = -15.0f;
            offset[2] = 0.0f;
            break;
        case 1:
            offset[0] = 40.0f;
            offset[1] = 10.0f;
            offset[2] = op_random(15.0f);
            break;
        case 2:
            offset[0] = -40.0f;
            offset[1] = 10.0f;
            offset[2] = op_random(15.0f);
            break;
        }
        vec3_add_rotated_offset(yaw_rot, sub->end, offset);
        vec3_dir_to_pitch_yaw(sub->rotation, sub->start, sub->end);
        sub->remaining = (s32)(vec3_distance(sub->start, sub->end) / 10.0f);
        if (sub->remaining < 0) {
            sub->remaining = 1;
        }
        if (i == 0) {
            sub->remaining += 2;
        }
        sub->duration = sub->remaining;
        particle_mgr_start(&g_particle_mgr, &sub->object, 3, 0, 0, 0, 0.08f);
        {
            void *dst = &sub->object.rot.q;
            MMI_COPY_VEC_A3(dst, sub->rotation);
        }
        sub->target = i;
        {
            P8Task *t = effect_task_alloc(reels_aurochs_ball_flight_task_underwater);
            t->arg.work = sub;
            effect_task_enqueue(t);
        }
    }

    group->completed = 0;
    group->count = 3;
    particle_mgr_free(&g_particle_mgr, &base->items[32]);
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}

void reels_aurochs_wait_done(EffectScript *task)
{
    FinalGroup *group = &g_scene->aurochs;

    if (group->count == group->completed) {
        group->done = 1;
        task->state = EFFECT_SCRIPT_RUNNING;
    }
}
