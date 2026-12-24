#include "desperado.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
extern P8Targets g_targets;
extern DesperadoTarget g_target_hit_states[];

extern s32 effect_target_get_chr_id(s32);
extern void effect_apply_damage(s32, s32);
extern void desperado_get_muzzle_mtx(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

s32 desperado_is_target_in_arc(s32 index);

void desperado_hit_scan_task(void)
{
    DesperadoTarget *target = g_target_hit_states;
    s32 i;

    for (i = 0; i < g_targets.count; i++, target++) {
        if (target->scanDelay > 0) {
            target->scanDelay--;
        } else if (target->hit == 0) {
            if (desperado_is_target_in_arc(i) == 1) {
                target->hit = 1;
            }
        } else if (target->damageDelay > 0) {
            target->damageDelay--;
            if (target->damageDelay == 0) {
                effect_apply_damage(effect_target_get_chr_id(i), 0);
            }
        }
    }
}

s32 desperado_is_target_in_arc(s32 index)
{
    float matrix[16];
    Vec4 muzzle;
    Vec4 point;
    Vec4 aim;
    Vec4 direction;
    double d;

    desperado_get_muzzle_mtx(matrix);
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = -1000.0f;
    point.w = 1.0f;
    sceVu0ApplyMatrix(&point, matrix, &point);
    desperado_get_muzzle_pos(&muzzle);
    vec3_dir_to_pitch_yaw(&aim, &muzzle, &point);
    effect_target_get_pos(index, &point, 0);
    vec3_dir_to_pitch_yaw(&direction, &muzzle, &point);
    d = (double)(aim.y - direction.y);
    if (d < 0.0) {
        d = 0.0 - d;
    }
    return d < 0.6283185482025146;
}
