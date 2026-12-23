#include "scene.h"
#include "externs.h"
#include "vu0.h"


extern void slice_dice_dash_setup(TargetMotion_09492 *);
extern int slice_dice_near_waypoint_3d(TargetMotion_09492 *);
extern int slice_dice_near_dest_3d(TargetMotion_09492 *);
extern int slice_dice_uw_dash_step_3d(TargetMotion_09492 *);
extern int slice_dice_decel_step(TargetMotion_09492 *);
extern void slice_dice_strike_start(TargetMotion_09492 *);
extern void slice_dice_return_start(TargetMotion_09492 *);
extern void effect_target_set_yaw(int, float);
extern void effect_target_get_pos(int, void *, int);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_se_3d_play(void *, int, void *, int);

static __inline__ void copy_vec4(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void slice_dice_combo_update(EffectScript *a0)
{
    float pos[4];
    TargetMotion_09492 *s = &D_01B09098->motion;

    switch (s->phase) {
    case 0:
        slice_dice_dash_setup(s);
        s->phase = 1;
        s->next++;
        break;
    case 1:
        {
            int r1 = slice_dice_uw_dash_step_3d(s);
            int r2 = slice_dice_near_waypoint_3d(s);
            if (r2 == 1 || r1 == 1) {
                slice_dice_strike_start(s);
                s->phase = 2;
            }
        }
        break;
    case 2:
        {
            int r1 = slice_dice_decel_step(s);
            if (r1 == 1) {
                if (s->next < s->count) {
                    s->phase = 0;
                } else {
                    effect_motion_seq_end(&D_01B09078, 0);
                    a0->state = r1;
                }
            } else if (s->remaining == 0x17) {
                effect_target_get_pos(-1, pos, 0);
                effect_se_3d_play(D_01B0EA20, 2, pos, 0x100);
                copy_vec4(s->turnRotation, s->targetRotation);
                s->turnFrames = 10;
            }
        }
        break;
    case 3:
        slice_dice_dash_setup(s);
        s->phase = 4;
        break;
    case 4:
        {
            int r1 = slice_dice_uw_dash_step_3d(s);
            int r2 = slice_dice_near_dest_3d(s);
            if (r2 == 1 || r1 == 1) {
                slice_dice_return_start(s);
                s->phase = 2;
            }
        }
        break;
    }

    if (s->turnFrames > 0) {
        float ang;
        float t;
        s->turnFrames--;
        ang = angle_unwrap_signed(s->initialRotation[1], s->turnRotation[1]);
        t = (float)s->turnFrames / 10.0f;
        ang = ang * (1.0f - t) + s->initialRotation[1] * t;
        if (ang > 3.14159274f) {
            ang -= 6.28318548f;
        } else if (ang < -3.14159274f) {
            ang += 6.28318548f;
        }
        effect_target_set_yaw(-1, ang);
    }
}
