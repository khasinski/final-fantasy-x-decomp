#include "scene.h"

extern void slice_dice_dash_setup(TargetMotion_09492 *);
extern int slice_dice_near_waypoint_3d(TargetMotion_09492 *);
extern int slice_dice_near_dest_3d(TargetMotion_09492 *);
extern int slice_dice_uw_dash_step_3d(TargetMotion_09492 *);
extern int slice_dice_decel_step(TargetMotion_09492 *);
extern void slice_dice_strike_start(TargetMotion_09492 *);
extern void slice_dice_return_start(TargetMotion_09492 *);
extern void effect_target_set_yaw(int, float);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_se_3d_play(void *, int, void *, int);

void slice_dice_combo_update(EffectScript *script)
{
    float pos[4];
    TargetMotion_09492 *motion = &g_scene->motion;

    switch (motion->phase) {
    case 0:
        slice_dice_dash_setup(motion);
        motion->phase = 1;
        motion->next++;
        break;
    case 1:
        {
            int done = slice_dice_uw_dash_step_3d(motion);
            int near = slice_dice_near_waypoint_3d(motion);
            if (near == 1 || done == 1) {
                slice_dice_strike_start(motion);
                motion->phase = 2;
            }
        }
        break;
    case 2:
        {
            int done = slice_dice_decel_step(motion);
            if (done == 1) {
                if (motion->next < motion->count) {
                    motion->phase = 0;
                } else {
                    effect_motion_seq_end(&g_motion_seq, 0);
                    script->state = done;
                }
            } else if (motion->remaining == 0x17) {
                effect_target_get_pos(-1, pos, 0);
                effect_se_3d_play(g_effect_oef2_data, 2, pos, 0x100);
                copy_vec4_a3(motion->turnRotation, motion->targetRotation);
                motion->turnFrames = 10;
            }
        }
        break;
    case 3:
        slice_dice_dash_setup(motion);
        motion->phase = 4;
        break;
    case 4:
        {
            int done = slice_dice_uw_dash_step_3d(motion);
            int near = slice_dice_near_dest_3d(motion);
            if (near == 1 || done == 1) {
                slice_dice_return_start(motion);
                motion->phase = 2;
            }
        }
        break;
    }

    if (motion->turnFrames > 0) {
        float ang;
        float t;
        motion->turnFrames--;
        ang = angle_unwrap_signed(motion->initialRotation[1], motion->turnRotation[1]);
        t = (float)motion->turnFrames / 10.0f;
        ang = ang * (1.0f - t) + motion->initialRotation[1] * t;
        if (ang > 3.14159274f) {
            ang -= 6.28318548f;
        } else if (ang < -3.14159274f) {
            ang += 6.28318548f;
        }
        effect_target_set_yaw(-1, ang);
    }
}
