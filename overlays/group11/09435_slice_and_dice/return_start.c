#include "target_motion.h"

extern const P8MotCmd g_return_turn_pos_motion_cmds[];
extern const P8MotCmd g_return_turn_neg_motion_cmds[];

extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);

void slice_dice_return_start(TargetMotion_09435 *motion)
{
    float angle;
    const P8MotCmd *commands;

    slice_dice_compute_dash_path(motion);
    angle = angle_unwrap_signed(motion->initialRotation[1], motion->targetRotation[1]);
    if (motion->initialRotation[1] <= angle) {
        commands = g_return_turn_pos_motion_cmds;
    } else {
        commands = g_return_turn_neg_motion_cmds;
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, commands);
    effect_target_get_pos(-1, motion->start, 0);
    copy_vec4_a3(motion->end, motion->pivot);
    motion->duration = 0x1A;
    motion->remaining = 0x1A;
}
