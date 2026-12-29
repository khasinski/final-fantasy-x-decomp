#include "shot.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "effect_runtime.h"
extern P8Targets g_targets;
extern DesperadoTarget g_target_hit_states[];

extern s32 effect_target_get_chr_id(s32);
extern void effect_apply_damage(s32, s32);
extern void desperado_get_muzzle_mtx(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

s32 desperado_is_target_in_arc(s32 target_idx);

void desperado_hit_scan_task(P8Task *task)
{
    DesperadoTarget *hit_state = g_target_hit_states;
    s32 i;

    for (i = 0; i < g_targets.count; i++, hit_state++) {
        if (hit_state->scanDelay > 0) {
            hit_state->scanDelay--;
        } else if (hit_state->hit == 0) {
            if (desperado_is_target_in_arc(i) == 1) {
                hit_state->hit = 1;
            }
        } else if (hit_state->damageDelay > 0) {
            hit_state->damageDelay--;
            if (hit_state->damageDelay == 0) {
                effect_apply_damage(effect_target_get_chr_id(i), 0);
            }
        }
    }
}

s32 desperado_is_target_in_arc(s32 target_idx)
{
    float matrix[16];
    Vec4 muzzle_pos;
    Vec4 to_pos;
    Vec4 aim_ang;
    Vec4 target_ang;
    double d;

    desperado_get_muzzle_mtx(matrix);
    to_pos.x = 0.0f;
    to_pos.y = 0.0f;
    to_pos.z = -1000.0f;
    to_pos.w = 1.0f;
    sceVu0ApplyMatrix(&to_pos, matrix, &to_pos);
    desperado_get_muzzle_pos(&muzzle_pos);
    vec3_dir_to_pitch_yaw(&aim_ang, &muzzle_pos, &to_pos);
    effect_target_get_pos(target_idx, &to_pos, 0);
    vec3_dir_to_pitch_yaw(&target_ang, &muzzle_pos, &to_pos);
    d = (double)(aim_ang.y - target_ang.y);
    if (d < 0.0) {
        d = 0.0 - d;
    }
    return d < 0.6283185482025146;
}
