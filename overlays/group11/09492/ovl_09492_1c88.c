#include "scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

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

int slice_dice_near_waypoint_3d(TargetMotion_09492 *sub)
{
    float pos[4];

    effect_target_get_pos(-1, pos, 0);
    return vec3_distance(pos, sub->waypoint) < 30.0f;
}

int slice_dice_near_dest_3d(TargetMotion_09492 *sub)
{
    float pos[4];

    effect_target_get_pos(-1, pos, 0);
    return vec3_distance(pos, sub->destination) < 30.0f;
}

void slice_dice_combo_init(void)
{
    TargetScene *w = D_01B09098;
    TargetMotion_09492 *sub = &w->motion;

    sub->count = effect_targets_pick_weighted_hits(sub->targets);
    sub->next = 0;
    sub->phase = 0;
    sub->unk97C = 0;
    if (sub->preset != -1) {
        sub->phase = 3;
    } else {
        MsSetAllBodyHit(1);
    }
    MsSetChrMoveFlagAll(0);
    effect_target_set_move_flag(-1, 1);
}

void slice_dice_set_pos_clamped(float *pos)
{
    TargetScene *w = D_01B09098;

    if (w->motion.limitRadius == 1) {
        float center[4];
        effect_get_map_center(center);
        if (vec3_distance_xz(center, pos) >= 98.0f) {
            return;
        }
    }
    effect_target_set_pos(-1, pos);
}

int slice_dice_uw_dash_step_3d(TargetMotion_09492 *sub)
{
    float pos[4];
    float rot[4];
    float ofs[4];

    if (sub->duration == 0 || sub->remaining <= 0) {
        return 1;
    }
    effect_target_get_pos(-1, pos, 0);
    vec3_dir_to_pitch_yaw(rot, pos, sub->pivot);
    rot[2] = 0.0f;
    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = -3.5f;
    ofs[3] = 1.0f;
    vec3_add_rotated_offset(rot, pos, ofs);
    slice_dice_set_pos_clamped(pos);
    sub->remaining--;
    return sub->remaining <= 0;
}

void slice_dice_uw_emit_bubbles(void)
{
    float pos[4];
    ShapeAnimation *tex;
    int i;

    tex = *particle_mgr_get_shape_anim(&D_01B08FD0, 3);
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

int slice_dice_decel_step(TargetMotion_09492 *sub)
{
    float pos[4];
    float t;
    int i;

    if (sub->remaining > 0) {
        sub->remaining--;
    }
    t = (float)sub->remaining / (float)sub->duration;
    for (i = 0; i < 3; i++) {
        float d = sub->end[i] - sub->start[i];
        pos[i] = sub->start[i] + curve_blend_5pt(d, d * 1.1f, d * 0.8f, d * 0.4f, 0.0f, t);
    }
    slice_dice_set_pos_clamped(pos);
    if (sub->remaining < 20) {
        slice_dice_uw_emit_bubbles();
    }
    return sub->remaining <= 0;
}
