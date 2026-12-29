#ifndef OVL_09617_TRIUMPHANT_GRASP_H
#define OVL_09617_TRIUMPHANT_GRASP_H

#include "shared/ego/character/effect_character.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/math/mov_mat.h"

/* Triumphant Grasp: the objects of its scene. */

/* Moves the caster. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x018 */
    int timer;                  /* 0x01C */
    int frame;                  /* 0x020 */
    int motionSet;              /* 0x024 row of the motion table */
    float ground;               /* 0x028 height at which the caster stops */
    EgoChr *caster;             /* 0x02C */
    EgoStdMat transform;        /* 0x030 */
    EgoVec position;            /* 0x180 */
    EgoVec scale;               /* 0x1B0 */
    EgoIVec rotation;           /* 0x1E0 */
} GraspCasterMotion;

/* Holds the target in the hand of the caster, then throws it down. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x018 */
    int frame;                  /* 0x01C */
    int timer;                  /* 0x020 */
    u8 pad24[4];
    int w28;                    /* 0x028 only cleared */
    float progress;             /* 0x02C */
    EgoChr *target;             /* 0x030 */
    EgoChr *caster;             /* 0x034 */
    EgoBoneMat *hand;            /* 0x038 */
    EgoFloat4 throwStart;       /* 0x040 */
    EgoFloat4 throwPath;        /* 0x050 */
    EgoVec targetScale;         /* 0x060 */
    EgoVec hitPosition;         /* 0x090 */
    EgoVec hitScale;            /* 0x0C0 */
    EgoIVec rotation;           /* 0x0F0 */
    EgoMovMat matrix;   /* 0x120 */
    EgoStdMat hitTransform;     /* 0x2E0 */
    EgoNdPart hit;              /* 0x430 */
    EgoSe sound;                /* 0x530 */
} GraspGrab;

/* Particle that grows in the hand. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x018 */
    int w1C;                    /* 0x01C only cleared */
    float minSize;              /* 0x020 */
    float size;                 /* 0x024 */
    u8 pad28[8];
    EgoVec scale;               /* 0x030 */
    EgoStdMat transform;        /* 0x060 */
    EgoNdPart particle;         /* 0x1B0 */
} GraspScale;

/* Position with a fixed offset from a bone. */
typedef struct {
    EgoVec position;
    EgoFloat4 offset;           /* 0x30 */
    u8 pad40[0x10];
} GraspOffsetPosition;

/* Draws a character among the particles. */
typedef struct {
    EgoNode node;
    EgoChr *chr;                /* 0x1C */
    u8 pad20[0x10];
} EgoChrDraw;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x0018 */
    int frame;                  /* 0x001C */
    int timer;                  /* 0x0020 */
    u8 pad24[0x0C];
    EgoChr caster;              /* 0x0030 */
    EgoChr target;              /* 0x00D0 */
    EgoVec palmPosition;        /* 0x0170 */
    EgoVec palmScale;           /* 0x01A0 */
    EgoVec eyeScale;            /* 0x01D0 */
    EgoVec blastScale;          /* 0x0200 */
    u8 pad230[0x50];
    EgoBoneMat head;             /* 0x0280 */
    EgoBoneMat hand;             /* 0x03E0 */
    GraspOffsetPosition eyePositions[2]; /* 0x0540 */
    EgoNdPart eyes[2];          /* 0x05E0 */
    EgoNdPart palm;             /* 0x07E0 */
    EgoNdPart blast;            /* 0x08E0 */
    EgoStdMat eyeTransforms[2]; /* 0x09E0 */
    EgoStdMat palmTransform;    /* 0x0C80 */
    EgoStdMat blastTransform;   /* 0x0DD0 */
    EgoChrDraw targetDraw;      /* 0x0F20 */
    EgoVec soundPosition;       /* 0x0F50 */
    u8 padF80[0x10];
    EgoSe sound;                /* 0x0F90 */
    GraspCasterMotion motion;   /* 0x0FD0 */
    GraspGrab grab;             /* 0x11E0 */
    GraspScale grow;            /* 0x1750 */
} GraspScene;

#if defined(__R5900__)
typedef char GraspLayout[
    sizeof(GraspCasterMotion) == 0x210 && sizeof(EgoMovMat) == 0x1C0 && sizeof(GraspGrab) == 0x570 &&
    offsetof(GraspScene, caster) == 0x30 && offsetof(GraspScene, palmPosition) == 0x170 &&
    offsetof(GraspScene, eyes) == 0x5E0 && offsetof(GraspScene, targetDraw) == 0xF20 &&
    offsetof(GraspScene, motion) == 0xFD0 && offsetof(GraspScene, grow) == 0x1750 ? 1 : -1];
#endif

extern void triumphant_grasp_caster_motion_start(GraspCasterMotion *, EgoChr *caster);
extern void triumphant_grasp_grab_start(GraspGrab *, EgoChr *target, EgoChr *caster, EgoBoneMat *hand);
extern void triumphant_grasp_scale_start(GraspScale *, EgoStdMat *parent, EgoVec *position);

#endif /* OVL_09617_TRIUMPHANT_GRASP_H */
