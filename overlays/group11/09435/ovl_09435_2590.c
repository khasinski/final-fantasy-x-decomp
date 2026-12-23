#include "effect_script.h"
#include "common.h"
#include "externs.h"
#include "vu0.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0x720];
    float v720[4];
    float v730[4];
    float v740[4];
    u8 pad750[0x208];
    int f958;
    int f95C;
    int f960;
    int f964;
    int f968;
    int f96C;
} Sub2590;

typedef struct {
    u8 pad00[0x280];
    Sub2590 sub;
} Work2590;

extern Work2590 *D_01B09248;
extern u8 D_01B09228[];

extern void slice_dice_dash_setup(Sub2590 *);
extern int slice_dice_near_waypoint_xz(Sub2590 *);
extern int slice_dice_near_dest_xz(Sub2590 *);
extern int slice_dice_dash_step_xz(Sub2590 *);
extern int slice_dice_decel_step(Sub2590 *);
extern void slice_dice_strike_start(Sub2590 *);
extern void slice_dice_return_start(Sub2590 *);
extern void effect_target_set_yaw(int, float);
extern void effect_target_get_pos(int, void *, int);
extern void effect_motion_seq_end(void *, int);
extern void effect_se_3d_play(void *, int, void *, int);

void slice_dice_combo_update(EffectScript *a0)
{
    float pos[4];
    Sub2590 *s = &D_01B09248->sub;

    switch (s->f96C) {
    case 0:
        slice_dice_dash_setup(s);
        s->f96C = 1;
        s->f958++;
        break;
    case 1:
        {
            int r1 = slice_dice_dash_step_xz(s);
            int r2 = slice_dice_near_waypoint_xz(s);
            if (r2 == 1 || r1 == 1) {
                slice_dice_strike_start(s);
                s->f96C = 2;
            }
        }
        break;
    case 2:
        {
            int r1 = slice_dice_decel_step(s);
            if (r1 == 1) {
                if (s->f958 < s->f95C) {
                    s->f96C = 0;
                } else {
                    effect_motion_seq_end(D_01B09228, 0);
                    a0->state = r1;
                }
            } else if (s->f960 == 0x17) {
                effect_target_get_pos(-1, pos, 0);
                effect_se_3d_play(D_01B0ED00, 0, pos, 0x100);
                copy_vec4_a3(s->v740, s->v730);
                s->f968 = 10;
            }
        }
        break;
    case 3:
        slice_dice_dash_setup(s);
        s->f96C = 4;
        break;
    case 4:
        {
            int r1 = slice_dice_dash_step_xz(s);
            int r2 = slice_dice_near_dest_xz(s);
            if (r2 == 1 || r1 == 1) {
                slice_dice_return_start(s);
                s->f96C = 2;
            }
        }
        break;
    }

    if (s->f968 > 0) {
        float ang;
        float t;
        s->f968--;
        ang = angle_unwrap_signed(s->v720[1], s->v740[1]);
        t = (float)s->f968 / 10.0f;
        ang = ang * (1.0f - t) + s->v720[1] * t;
        if (ang > 3.14159274f) {
            ang -= 6.28318548f;
        } else if (ang < -3.14159274f) {
            ang += 6.28318548f;
        }
        effect_target_set_yaw(-1, ang);
    }
}
