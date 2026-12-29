#include "scene.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/battle/resident_api.h"

extern void MsSetAllBodyHit(int);
extern void MsSetChrMoveFlagAll(int);

extern void effect_target_set_pos(int, float *);
extern void effect_target_set_move_flag(int, int);
extern int effect_targets_pick_weighted_hits(u8 *);
extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern float vec3_distance(float *, float *);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

int slice_dice_near_waypoint_3d(TargetMotion_09492 *motion)
{
    float pos[4];

    effect_target_get_pos(-1, pos, 0);
    return vec3_distance(pos, motion->waypoint) < 30.0f;
}

int slice_dice_near_dest_3d(TargetMotion_09492 *motion)
{
    float pos[4];

    effect_target_get_pos(-1, pos, 0);
    return vec3_distance(pos, motion->destination) < 30.0f;
}

void slice_dice_combo_init(void)
{
    TargetScene *scene = g_scene;
    TargetMotion_09492 *motion = &scene->motion;

    motion->count = effect_targets_pick_weighted_hits(motion->targets);
    motion->next = 0;
    motion->phase = 0;
    motion->unk97C = 0;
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
    TargetScene *scene = g_scene;

    if (scene->motion.limitRadius == 1) {
        float center[4];
        effect_get_map_center(center);
        if (vec3_distance_xz(center, pos) >= 98.0f) {
            return;
        }
    }
    effect_target_set_pos(-1, pos);
}

int slice_dice_uw_dash_step_3d(TargetMotion_09492 *motion)
{
    float pos[4];
    float rot[4];
    float ofs[4];

    if (motion->duration == 0 || motion->remaining <= 0) {
        return 1;
    }
    effect_target_get_pos(-1, pos, 0);
    vec3_dir_to_pitch_yaw(rot, pos, motion->pivot);
    rot[2] = 0.0f;
    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = -3.5f;
    ofs[3] = 1.0f;
    vec3_add_rotated_offset(rot, pos, ofs);
    slice_dice_set_pos_clamped(pos);
    motion->remaining--;
    return motion->remaining <= 0;
}

void slice_dice_uw_emit_bubbles(void)
{
    float pos[4];
    ShapeAnimation *tex;
    int i;

    tex = *particle_mgr_get_shape_anim(&g_particle_mgr, 3);
    effect_target_get_pos(-1, pos, 0);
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
        p->velocity[1] = -(op_random(0.5f) + 0.2f);
        p->velocity[2] = op_random(0.25f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = -0.02f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.02f;
        p->life = 0x18;
        p->colorDuration = 0x18;
        p->endColor.rgba[3] = 0;
    }
}

int slice_dice_decel_step(TargetMotion_09492 *motion)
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
        slice_dice_uw_emit_bubbles();
    }
    return motion->remaining <= 0;
}
