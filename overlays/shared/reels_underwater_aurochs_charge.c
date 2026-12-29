#include "reels_underwater_scene_work.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 g_effect_oef2_data[];
extern u8 g_tex_se_oef2_data[];

void effect_caster_weapon_sync_pobj_pos(P8PObj *);
void effect_caster_weapon_get_pos(void *pos);
void blitz_weapon_draw_mdc_underwater(void *rot, void *pos, s32 opacity);
int effect_target_get_chr_id(u32 idx);
int effect_apply_damage(void *chr, s32 hit);
void effect_vibrate_stream_play(void *resource, s32 entry, s32 vibration);
void effect_se_3d_play(void *resource, s32 sound, void *pos, s32 volumeScale);
void effect_targets_get_center_pos(void *pos);
void vec3_add_rotated_offset(void *rot, void *pos, void *offset);
void vec3_dir_to_pitch_yaw(void *angles, void *from, void *to);
float vec3_distance(void *a, void *b);
void effect_caster_weapon_hide(void);
void *effect_caster_weapon_get_handle(void);
float op_random(float f);

void reels_attack_aura_free(void)
{
    particle_mgr_free(&g_particle_mgr, &g_scene->objects[15]);
}

void reels_aurochs_charge_start(void)
{
    ReelsScene *scene = g_scene;
    P8PppMgr *manager;
    P8PObj *object = &scene->objects[5];

    manager = &g_particle_mgr;
    particle_mgr_start(manager, object, 5, 0.4f, 0, 0, 0);
    copy_vec(scene->objects[5].trans.f, scene->origin);
    {
        float offsetZ = -5.0f;
        float scale;
        float heading;
        scale = 0.08f;
        heading = scene->yaw;
        object->offset.v.z = offsetZ;
        object->rot.v.y = heading;
        object = &scene->objects[32];
        particle_mgr_start(manager, object, 32, scale, 0, 0, 0);
    }
    object->rot.v.y = scene->yaw;
    object->on_tick = effect_caster_weapon_sync_pobj_pos;
}

void reels_aurochs_ground_aura_start_underwater(void)
{
    ReelsScene *scene = g_scene;
    P8PObj *object = &scene->objects[16];

    particle_mgr_start(&g_particle_mgr, object, 16, 0.2f, 0, 0, 0);
    copy_vec(scene->objects[16].trans.f, scene->origin);
    object->rot.v.y = scene->yaw;
    object->offset.v.z = -18.0f;
    object->trans.v.y += 5.0f;
}

void reels_aurochs_throw_flash_start(void)
{
    ReelsScene *scene = g_scene;
    P8PObj *object = &scene->objects[2];

    particle_mgr_start(&g_particle_mgr, object, 2, 0.1f, 0, 0, 0);
    effect_caster_weapon_get_pos(scene->objects[2].trans.f);
    object->rot.v.x = 0.031415928f;
    object->rot.v.y = scene->yaw;
    object->offset.v.y = 4.0f;
}

void reels_aurochs_ball_flight_task_underwater(P8Task *task)
{
    float pos[4];
    TrailFlight *item = task->arg.work;
    ReelsScene *scene = g_scene;
    TrailBurst *group = &scene->burst;
    s32 remaining;
    float t;
    float passed;
    s32 i;
    void *position;

    remaining = item->remaining;
    if (remaining > 0) {
        remaining--;
        item->remaining = remaining;
    }

    t = (float)remaining / (float)item->duration;
    passed = 1.0f - t;
    for (i = 0; i < 3; i++) {
        pos[i] = item->end[i] * passed + item->start[i] * t;
    }
    pos[3] = 1.0f;
    {
        float *rotation = item->angles;
        position = &item->moving.trans.q;
        blitz_weapon_draw_mdc_underwater(rotation, pos, 128);
    }
    MMI_COPY_VEC_A3(position, pos);

    if (item->remaining <= 0) {
        P8PObj *object;
        if (item->target == 0) {
            for (i = 0; i < scene->current->count; i++) {
                effect_apply_damage(effect_target_get_chr_id(scene->current->targets[i]), 0);
            }
            effect_vibrate_stream_play(g_effect_oef2_data, 1, 2);
            effect_se_3d_play(g_tex_se_oef2_data, 18, item->end, 256);
        }
        object = &item->impact;
        particle_mgr_start(&g_particle_mgr, object, 4, 0.4f, 0, 0, 0);
        MMI_COPY_VEC_A3(&object->trans.q, item->end);
        object->rot.v.y = scene->yaw;
        object->trans.v.y -= 0.5f;
        particle_mgr_free(&g_particle_mgr, &item->moving);
        {
            TrailBurst *burst = group;
            burst->completed += 1;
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
    ReelsScene *scene = g_scene;
    TrailBurst *group = &scene->burst;
    TrailFlight *item = group->items;
    s32 i;

    effect_caster_weapon_get_pos(start_pos);
    yaw_rot[0] = 0.0f;
    yaw_rot[1] = scene->yaw;
    yaw_rot[2] = 0.0f;
    yaw_rot[3] = 0.0f;
    offset[3] = 1.0f;
    effect_targets_get_center_pos(target_pos);

    for (i = 0; i < 3; i++, item++) {
        MMI_COPY_VEC_A3(item->start, start_pos);
        MMI_COPY_VEC_A3(item->end, target_pos);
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
        vec3_add_rotated_offset(yaw_rot, item->end, offset);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) / 10.0f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        if (i == 0) {
            item->remaining += 2;
        }
        item->duration = item->remaining;
        particle_mgr_start(&g_particle_mgr, &item->moving, 3, 0.08f, 0, 0, 0);
        {
            void *dst = &item->moving.rot.q;
            MMI_COPY_VEC_A3(dst, item->angles);
        }
        item->target = i;
        {
            P8Task *task = effect_task_alloc(reels_aurochs_ball_flight_task_underwater);
            task->arg.work = item;
            effect_task_enqueue(task);
        }
    }

    group->completed = 0;
    group->count = 3;
    particle_mgr_free(&g_particle_mgr, &scene->objects[32]);
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}

void reels_aurochs_wait_done(EffectScript *task)
{
    TrailBurst *group = &g_scene->burst;

    if (group->count == group->completed) {
        group->finished = 1;
        task->state = EFFECT_SCRIPT_RUNNING;
    }
}
