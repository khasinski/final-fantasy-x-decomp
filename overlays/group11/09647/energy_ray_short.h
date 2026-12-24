#ifndef OVL_09647_ENERGY_RAY_SHORT_H
#define OVL_09647_ENERGY_RAY_SHORT_H

#include "ego_init.h"

/* Rotation that makes an object look from one point to another. */
typedef struct EgoLookAng {
    EgoNode node;
    u8 pad1C[0x14];
    EgoVec *to;                 /* 0x30 */
    EgoVec *from;               /* 0x34 */
    int offset[3];              /* 0x38 */
    float weight[3];            /* 0x44 */
    u8 flags[3];                /* 0x50 */
    u8 pad53[0x0D];
} EgoLookAng;

typedef struct {
    EgoLookAng *look;
    EgoIVec *rotation;          /* parent node, the rotation that is set */
    EgoVec *to;
    EgoVec *from;
} EgoLookAngInit;

/* The battle camera of the effect: it stands at `eye` and looks at `target`, or both follow `frame`. */
typedef struct EgoCamera {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 eye;              /* 0x020 */
    EgoStdMat frame;            /* 0x030 */
    EgoVec framePosition;       /* 0x180 */
    EgoVec frameScale;          /* 0x1B0 */
    EgoIVec frameRotation;      /* 0x1E0 */
    EgoVec eyeOffset;           /* 0x210 eye relative to `frame` */
    EgoVec *target;             /* 0x240 */
    u8 pad244[0x0C];
    EgoFloat4 targetPoint;      /* 0x250 */
    int id;                     /* 0x260 of the battle camera */
    u8 flags;                   /* 0x264 bit 0: `eye` and `target` are used, bit 1: `targetPoint` instead of `target` */
} EgoCamera;

/* State of the scene. The full version of the effect (09194) has particles and a jump of the caster too. */
typedef struct {
    EgoTask task;
    float time;                 /* 0x018 */
    u8 state;                   /* 0x01C */
    u8 pad1D[3];
    EgoLookAng casterLook;      /* 0x020 turns the caster to the targets */
    EgoLookAng look;            /* 0x080 */
    EgoVec beamScale;           /* 0x0E0 */
    EgoIVec beamRotation;       /* 0x110 */
    EgoStdMat beamTransform;    /* 0x140 */
    u8 pad290[0x100];
    EgoVec glowScale;           /* 0x390 */
    EgoStdMat glowTransform;    /* 0x3C0 */
    u8 pad510[0x100];
    EgoFloat4 casterVelocity;   /* 0x610 set, but only 09194 moves the caster with it */
    u8 beam[1];                 /* 0x620 */
} EnergyRayScene;

extern void EgoLookAng_init(EgoLookAngInit *);

static __inline__ void ego_look_ang_init(EgoLookAng *look, EgoIVec *rotation, EgoVec *to, EgoVec *from)
{
    EgoLookAngInit m;
    m.look = look;
    m.rotation = rotation;
    m.to = to;
    m.from = from;
    EgoLookAng_init(&m);
}

#endif
