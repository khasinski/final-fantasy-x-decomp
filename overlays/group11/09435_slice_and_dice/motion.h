#ifndef OVL_09435_MOTION_H
#define OVL_09435_MOTION_H

#include "shared/motion/motion_sequence.h"
#include "vu0.h"
#include "effect_runtime.h"

/* Way of the character: it dashes from target to target. */
typedef struct {
    P8PObj parts[6];
    float initialRotation[4], targetRotation[4], turnRotation[4]; /* 0x720 */
    float destination[4], approach[4], waypoint[4];
    float velocity[4];          /* 0x780 of the dash, per frame */
    u8 pad790[0x10];
    float pivot[4], start[4], end[4]; /* 0x7A0 */
    u8 attachments[6][0x40];
    float radius;               /* 0x950 of the arena */
    int side, next, count;      /* 0x954 */
    int remaining, duration, turnFrames, phase;
    int preset, alternate, limitRadius, alternateSide, unk980;
    u8 targets[16];             /* 0x984 */
} TargetMotion_09435;

typedef struct {
    u8 pad00[0x260];
    float origin[4];            /* 0x260 */
    u8 pad270[0x10];
    TargetMotion_09435 motion;  /* 0x280 */
    u8 padC20[0x110];
    float yaw;                  /* 0xD30 */
    int afterimage, done;       /* 0xD34 */
} TargetScene;

typedef struct {
    int unk0, count;
} TargetList;

extern TargetList g_targets;
extern P8PppMgr g_particle_mgr;
extern P8Motion g_caster_motion_seq;
extern TargetScene *g_scene_work;

extern void effect_get_map_center(float *);
extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern float vec3_distance_xz(float *, float *);
extern int slice_dice_intersect_arena_circle(float *out, float *start, float *end, float radius);
extern void slice_dice_compute_dash_path(TargetMotion_09435 *);
extern void slice_dice_select_preset_waypoint(TargetMotion_09435 *);

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#endif /* OVL_09435_MOTION_H */
