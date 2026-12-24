#include "p8_motion.h"
#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}


static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

extern u8 g_effect_oef2_data[];
extern u8 g_tex_se_oef2_data[];
extern s32 g_attack_hit_particle_ids[];
extern float g_attack_hit_scales[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_ball_return_motion_cmds[];

void effect_caster_weapon_get_pos(void *pos);
void effect_target_get_pos(u32 idx, void *pos, s32 mode);
void vec3_dir_to_pitch_yaw(void *angles, void *from, void *to);
float vec3_distance(void *a, void *b);
void reels_status_ball_aura_start(void *item, s32 mode);
void reels_status_ball_flight_task_underwater(P8Task *);
void effect_caster_weapon_hide(void);
void *effect_caster_weapon_get_handle(void);
s32 effect_target_get_chr_id(s32 idx);
s32 MsGetSaveChrWeaponModel(s32 id);
void particle_apply_damage(P8PObj *);
void effect_vibrate_stream_play(void *resource, s32 entry, s32 vibration);
void effect_se_3d_play(void *resource, s32 sound, void *pos, s32 volumeScale);
void blitz_weapon_draw_mdc_underwater(void *rot, void *pos, s32 opacity);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
void effect_caster_weapon_show(void);
float bezier_eval_quad(float a, float b, float c, float t);
void effect_target_get_opt_pos(s32 idx, s32 point, void *pos);
void effect_color_flash_start(ColorTrack *flash, s32 duration);
void vec3_add_rotated_offset(void *rot, void *pos, void *offset);

void reels_attack_ball_drift_task_underwater(P8Task *task);
void reels_attack_ball_return_task_underwater(P8Task *task);

void reels_status_throw_selected_targets(void)
{
    float ballPosition[4];
    Scene9688 *scene = g_scene;
    TrailVolley *group = &scene->status;
    TrailFlight *item = group->items;
    s32 count;
    s32 i;

    count = scene->cur_slot->count;
    effect_caster_weapon_get_pos(ballPosition);
    for (i = 0; i < count; i++, item++) {
        u8 target = scene->cur_slot->targets[i];
        copy_vec(item->start, ballPosition);
        effect_target_get_pos(target, item->end, 4);
        vec3_dir_to_pitch_yaw(item->angles, item->start, item->end);
        item->remaining = (s32)(vec3_distance(item->start, item->end) * 0.125f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        item->duration = item->remaining;
        reels_status_ball_aura_start(item, group->mode);
        copy_vec(&item->moving.rot.q, item->angles);
        item->index = i;
        item->target = target;
        {
            P8Task *task = effect_task_alloc(reels_status_ball_flight_task_underwater);
            task->arg.work = item;
            effect_task_enqueue(task);
        }
    }
    group->count = count;
    group->completed = 0;
    particle_mgr_free(&g_particle_mgr, group->source);
    effect_caster_weapon_hide();
    Ch_SetTransparent(effect_caster_weapon_get_handle(), 0.0f, 1);
}

void reels_status_wait_done(EffectScript *task)
{
    TrailVolley *group = &g_scene->status;

    if (group->count == group->completed) {
        group->finished = 1;
        task->state = EFFECT_SCRIPT_RUNNING;
    }
}

void reels_attack_aura_start(void)
{
    Scene9688 *scene = g_scene;
    P8PObj *object = &scene->items[15];

    particle_mgr_start(&g_particle_mgr, object, 15, 0, 0, 0, 0.5f);
    copy_vec(&object->trans.q, scene->origin);
    scene->attack.mode = 0;
    object->rot.v.y = scene->heading;
}

void reels_attack_hit_start_with_se(TrailFlight *item, float *rotation)
{
    P8PObj *object = &item->impact;
    s32 index = MsGetSaveChrWeaponModel(effect_target_get_chr_id(-1)) - 16425;
    s32 sound;

    particle_mgr_start(&g_particle_mgr, object, g_attack_hit_particle_ids[index], 0, 0, particle_apply_damage, g_attack_hit_scales[index]);
    copy_vec(&object->trans.q, item->end);
    *object->rot.f = rotation[0];
    *(object->rot.f + 1) = rotation[1];
    object->param.chr = effect_target_get_chr_id(item->target);
    if (g_scene->attack.mode == 0) {
        sound = 13;
        effect_vibrate_stream_play(g_effect_oef2_data, 1, 0);
    } else {
        sound = 11;
        effect_vibrate_stream_play(g_effect_oef2_data, 1, 1);
    }
    effect_se_3d_play(g_tex_se_oef2_data, sound, &object->trans.q, 256);
}

void reels_attack_ball_drift_task_underwater(P8Task *task)
{
    float previous[4];
    TrailFlight *item = task->arg.work;
    BounceGroup *group = &g_scene->attack;
    s32 alpha;

    if (item->remaining > 0) {
        item->remaining--;
    }
    {
        float *pos = item->start;
        float *vel;
        copy_vec(previous, pos);
        vel = item->velocity;
        item->velocity[1] += 0.05f;
        VU0_ADD_XYZ_INPLACE(pos, vel);
    }

    wrap_angle(&item->angles[0], item->angularVelocity[0]);
    wrap_angle(&item->angles[1], item->angularVelocity[2]);

    alpha = 128;
    if (item->remaining < 20) {
        alpha = (item->remaining * 128) / 20;
    }
    blitz_weapon_draw_mdc_underwater(item->angles, item->start, alpha);
    if (item->remaining <= 0) {
        group->completed += 1;
        effect_task_free(task);
    }
}

void reels_attack_ball_return_task_underwater(P8Task *task)
{
    float position[4];
    TrailFlight *item = task->arg.work;
    BounceGroup *group = &g_scene->attack;
    float t;
    float passed;
    s32 i;

    if (item->remaining > 0) {
        item->remaining--;
        if (item->remaining == 8) {
            effect_motion_seq_init(-1, &g_caster_motion_seq, g_ball_return_motion_cmds);
            group->delay = 39;
        }
        if (item->remaining == 0) {
            effect_caster_weapon_show();
        }
    }

    t = (float)item->remaining / (float)item->duration;
    passed = 1.0f - t;
    for (i = 0; i < 3; i++) {
        position[i] = item->start[i] * passed + item->end[i] * t;
    }
    position[1] = bezier_eval_quad(item->start[1], item->start[1] - 15.0f, item->end[1], t);
    position[3] = 1.0f;

    if (item->remaining <= 0) {
        group->delay -= 1;
        effect_target_get_opt_pos(-1, 5, position);
    }
    if (item->remaining > 0) {
        blitz_weapon_draw_mdc_underwater(item->angles, position, 128);
    }
    if (item->remaining <= 0 && group->delay <= 0) {
        group->completed += 1;
        effect_task_free(task);
    }
}

void reels_attack_ball_flight_task_underwater(P8Task *task)
{
    float position[4];
    float angles[4];
    float origin[4];
    TrailFlight *item = task->arg.work;
    Scene9688 *scene = g_scene;
    BounceGroup *group = &scene->attack;
    float t;
    float passed;
    s32 i;

    if (item->remaining > 0) {
        item->remaining--;
    }

    t = (float)item->remaining / (float)item->duration;
    passed = 1.0f - t;
    for (i = 0; i < 3; i++) {
        position[i] = item->end[i] * passed + item->start[i] * t;
    }
    position[3] = 1.0f;
    blitz_weapon_draw_mdc_underwater(item->angles, position, 128);

    if (item->remaining <= 0) {
        reels_attack_hit_start_with_se(item, item->angles);
        if (group->mode == 1) {
            ColorTrack *flash = &scene->flash;
            flash->blend = 72;
            flash->start[3] = 128;
            flash->start[2] = 128;
            flash->start[1] = 128;
            flash->start[0] = 128;
            flash->end[0] = 128;
            flash->end[1] = 128;
            flash->end[2] = 128;
            flash->end[3] = 0;
            flash->delay = 0;
            flash->fix = 0;
            effect_color_flash_start(flash, 20);
            item->duration += 8;
            item->remaining = item->duration;
            effect_target_get_opt_pos(-1, 11, item->start);
            task->top->fn = reels_attack_ball_return_task_underwater;
        } else {
            copy_vec(item->start, position);
            origin[0] = 0.0f;
            origin[1] = 0.0f;
            origin[2] = 0.0f;
            origin[3] = 1.0f;
            copy_vec(item->velocity, origin);
            position[0] = op_random(0.5f);
            position[1] = -(op_random(0.5f) + 1.0f);
            t = op_random(0.05f) + 0.05f;
            if (t < 0.025f && t > -0.025f) {
                t = 0.05f;
            }
            position[2] = -(t * 10.0f);
            position[3] = 1.0f;
            vec3_add_rotated_offset(item->angles, item->velocity, position);
            vec3_dir_to_pitch_yaw(angles, origin, position);
            position[0] = 0.0f;
            position[1] = 0.0f;
            position[2] = -0.7f;
            position[3] = 1.0f;
            copy_vec(item->direction, origin);
            vec3_add_rotated_offset(angles, item->direction, position);
            copy_vec(item->end, item->velocity);
            VU0_LENGTH_XYZ_A3(item->end[3], item->velocity);
            item->angularVelocity[0] = (op_random(0.1f) + 0.05f) * 3.1415927f;
            item->angularVelocity[1] = -(op_random_p(0.1f) + 0.05f) * 3.1415927f;
            item->angularVelocity[2] = 0.0f;
            item->remaining = 40;
            task->top->fn = reels_attack_ball_drift_task_underwater;
        }
    }
}

void reels_attack_volley_init_selected(void)
{
    Scene9688 *scene = g_scene;
    BounceGroup *group = &scene->attack;

    if (group->mode == 1) {
        effect_caster_weapon_hide();
        group->delay = 0;
    } else {
        group->delay = 0;
    }
    {
        FlightSlot *slot = scene->cur_slot;
        group->next = 0;
        group->count = slot->count;
    }
    group->completed = 0;
}
