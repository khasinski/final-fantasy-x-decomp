#ifndef OVL_09435_MOTION_H
#define OVL_09435_MOTION_H

#include "common.h"
#include "vu0.h"
#include "externs.h"

/* Way of the character: it dashes from target to target. */
typedef struct {
    u8 pad00[0x720];
    float initialRotation[4], targetRotation[4], turnRotation[4]; /* 0x720 */
    float destination[4], approach[4], waypoint[4];
    u8 pad780[0x20];
    float pivot[4], start[4], end[4]; /* 0x7A0 */
    u8 attachments[6][0x40];
    float radius;               /* 0x950 of the arena */
    int side, next, count;      /* 0x954 */
    int remaining, duration, turnFrames, phase;
    int preset, alternate, limitRadius, alternateSide, unk980;
    u8 targets[16];             /* 0x984 */
} TargetMotion_09435;

extern void effect_get_map_center(float *);
extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern float vec3_distance_xz(float *, float *);
extern int slice_dice_intersect_arena_circle(float *out, float *start, float *end, float radius);
extern void slice_dice_select_preset_waypoint(TargetMotion_09435 *);

#endif /* OVL_09435_MOTION_H */
