#include "common.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "scene.h"

extern float vec3_distance(void *, float *);
extern void effect_targets_get_center_pos(void *);
extern float effect_target_get_ground_y(s32);
extern void vec3_dir_to_pitch_yaw(void *, float *, void *);

void energy_rain_plan_backflip(void) {
    float dest_pos[4];
    float offset[4];
    float rot[4];
    EnergyRainWork *w = g_scene_work;
    float d;
    s32 n;

    if (w->lowBackflipScene == -1) {
        offset[1] = -80.0f;
    } else {
        offset[1] = -30.0f;
    }

    effect_target_get_pos(w->target, dest_pos, 0);
    rot[0] = 0.0f;
    rot[1] = w->yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    offset[0] = 0.0f;
    offset[2] = effect_target_get_width(w->target) + 50.0f;
    offset[3] = 1.0f;
    dest_pos[1] = w->origin.f[1];
    vec3_add_rotated_offset(rot, dest_pos, offset);

    copy_vec(&w->backflipEnd, dest_pos);
    w->backflipRotation.f[1] = w->yaw;
    d = vec3_distance(&w->vaultEnd, dest_pos);
    n = (s32)(d * 0.5f);
    if (n < 35) {
        n = 35;
    }
    w->backflipFrames = n;
    w->backflipDuration = n;
    effect_targets_get_center_pos(&w->center);
#ifndef FFX_EFFECT_EARLY
    if (MsGetBattleScene() == 0x018B0046) {
        w->center.f[1] = w->origin.f[1];
    } else
#endif
    {
        w->center.f[1] = effect_target_get_ground_y(0);
    }
    vec3_dir_to_pitch_yaw(&w->backflipRotation, dest_pos, &w->center);
}
