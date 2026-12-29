#ifndef OVL_09492_SCENE_H
#define OVL_09492_SCENE_H

#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "vu0.h"
#include "effect_runtime.h"

typedef struct {
    P8PObj parts[6];
    float initialRotation[4], targetRotation[4], turnRotation[4]; /* 0x720 */
    float destination[4], approach[4], waypoint[4];
    u8 pad780[0x20];
    float pivot[4], start[4], end[4];
    u8 attachments[6][0x40];
    int side, next, count; /* 0x950 */
    int remaining, duration, turnFrames, phase;
    int preset, alternate, limitRadius, alternateSide, unk97C;
    u8 targets[16];
} TargetMotion_09492;

typedef struct {
    u8 pad00[0x260];
    float origin[4];
    u8 pad270[0x10];
    TargetMotion_09492 motion; /* 0x280 */
    u8 padC10[0x120];
    float yaw;                  /* 0xD30 */
    int afterimage, done;       /* 0xD34 */
} TargetScene;

typedef struct {
    int unk0, count;
} TargetList;

extern P8Motion g_motion_seq;
extern TargetList g_targets;
extern P8PppMgr g_particle_mgr;
extern TargetScene *g_scene;

extern void slice_dice_compute_dash_path(TargetMotion_09492 *);

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

#endif
