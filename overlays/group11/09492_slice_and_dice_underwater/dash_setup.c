#include "scene.h"

extern const P8MotCmd g_dash_motion_cmds[];

extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern float vec3_distance(float *, float *);

/* Starts the dash to the next target: 3.5 units per frame, at most 300 frames. */
void slice_dice_dash_setup(TargetMotion_09492 *motion)
{
    float position[4];
    int frames;

    if (motion->next == 0) {
        effect_target_get_pos(-1, motion->pivot, 0);
        slice_dice_compute_dash_path(motion);
        copy_vec4_a3(motion->turnRotation, motion->targetRotation);
        motion->turnFrames = 6;
        motion->alternateSide = 1;
        effect_motion_seq_init(-1, &g_motion_seq, g_dash_motion_cmds);
    }
    effect_target_get_pos(-1, position, 0);
    frames = (int)(vec3_distance(position, motion->destination) / 3.5f);
    if (frames > 300) {
        frames = 300;
    }
    frames++;
    motion->duration = frames;
    motion->remaining = frames;
    copy_vec4_a3(motion->waypoint, motion->approach);
    copy_vec4_a3(motion->start, position);
    copy_vec4_a3(motion->end, motion->waypoint);
    copy_vec4_a3(motion->pivot, motion->destination);
}
