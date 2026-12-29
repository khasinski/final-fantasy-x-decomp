#include "target_motion.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/battle/resident_api.h"

extern void MsSetAllBodyHit(int);
extern void MsSetChrMoveFlagAll(int);

extern void effect_target_set_pos(int, float *);
extern void effect_target_set_move_flag(int, int);
extern int effect_targets_pick_weighted_hits(u8 *);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

int slice_dice_near_waypoint_xz(TargetMotion_09435 *motion)
{
    float pos[4];

    effect_target_get_pos(-1, pos, 0);
    return vec3_distance_xz(pos, motion->waypoint) < 30.0f;
}

int slice_dice_near_dest_xz(TargetMotion_09435 *motion)
{
    float pos[4];

    effect_target_get_pos(-1, pos, 0);
    return vec3_distance_xz(pos, motion->destination) < 30.0f;
}

void slice_dice_combo_init(void)
{
    TargetScene *scene = g_scene_work;
    TargetMotion_09435 *motion = &scene->motion;

    motion->count = effect_targets_pick_weighted_hits(motion->targets);
    motion->next = 0;
    motion->phase = 0;
    motion->unk980 = 0;
    if (motion->preset != -1) {
        motion->phase = 3;
    } else {
        MsSetAllBodyHit(1);
    }
    MsSetChrMoveFlagAll(0);
    effect_target_set_move_flag(-1, 1);
}

void slice_dice_set_pos_clamped(float *pos)
{
    TargetMotion_09435 *motion = &g_scene_work->motion;

    if (motion->limitRadius == 1) {
        float center[4];
        effect_get_map_center(center);
        if (vec3_distance_xz(center, pos) >= motion->radius - 2.0f) {
            return;
        }
    }
    effect_target_set_pos(-1, pos);
}

int slice_dice_dash_step_xz(TargetMotion_09435 *motion)
{
    float pos[4];

    if (motion->duration == 0 || motion->remaining <= 0) {
        return 1;
    }
    effect_target_get_pos(-1, pos, 0);
    pos[0] += motion->velocity[0];
    pos[2] += motion->velocity[2];
    slice_dice_set_pos_clamped(pos);
    motion->remaining--;
    return motion->remaining <= 0;
}

void slice_dice_emit_skid_dust(void)
{
    float pos[4];
    ShapeAnimation *tex;
    int i;

    tex = op_oef2_a_get((struct Oef2Hdr *)g_effect_oef2_data, 9, 0);
    effect_target_get_pos(-1, pos, 3);
    pos[1] -= 2.0f;
    for (i = 0; i < 1; i++) {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, tex);
        p->pos[0] = pos[0] + op_random(5.0f);
        p->pos[1] = pos[1];
        p->pos[2] = pos[2] + op_random(5.0f);
        p->pos[3] = 1.0f;
        p->velocity[0] = op_random(0.25f);
        p->velocity[1] = -op_random_p(0.25f);
        p->velocity[2] = op_random(0.25f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.4f;
        p->life = 0x20;
        p->colorDuration = 0;
    }
}

int slice_dice_decel_step(TargetMotion_09435 *motion)
{
    float pos[4];
    float t;
    int i;

    if (motion->remaining > 0) {
        motion->remaining--;
    }
    t = (float)motion->remaining / (float)motion->duration;
    for (i = 0; i < 3; i++) {
        float d = motion->end[i] - motion->start[i];
        pos[i] = motion->start[i] + curve_blend_5pt(d, d * 1.1f, d * 0.8f, d * 0.4f, 0.0f, t);
    }
    slice_dice_set_pos_clamped(pos);
    if (motion->remaining < 20) {
        slice_dice_emit_skid_dust();
    }
    return motion->remaining <= 0;
}
