#ifndef FFX_ENERGY_RAY_BEAM_H
#define FFX_ENERGY_RAY_BEAM_H

#include "shared/ego/task_and_control_init.h"
#include "shared/particle/trail/trail_effect.h"

enum { BEAM_HITS = 10 };

/* One beam of the energy ray with its two tasks: a laser along the points that its emitter leaves on the ground.
 * The long version of the effect (09194) has one matrix more than the short one (09647); the names are the same. */
typedef struct EnergyRayLongBeam {
    EgoFloat4 points[64];
    EgoTask damageTask;             /* 0x0400 */
    EgoTask motionTask;             /* 0x0418 */
    TrailAttachment emitter;        /* 0x0430 end points of the beam in the last frames */
    TrailEffect laser;              /* 0x0540 */
    EgoVec hitScale[BEAM_HITS];     /* 0x0EA0 the hits belong to the damage task */
    EgoStdMat hitMats[BEAM_HITS];   /* 0x1080 */
    EgoNdPart hitParts[BEAM_HITS];  /* 0x1DA0 */
    EgoVec hitPos[BEAM_HITS];       /* 0x27A0 */
    EgoVec scale;                   /* 0x2980 */
    EgoIVec rotation;               /* 0x29B0 */
    EgoStdMat transform;            /* 0x29E0 */
    EgoStdMat transform2B30;        /* 0x2B30 use not known */
    int spin[3];                    /* 0x2C80 added to `rotation` every frame */
    int damageState;                /* 0x2C8C 1: the ray hits */
    int state;                      /* 0x2C90 of the motion task */
    int hits;                       /* 0x2C94 */
    float damageTime;               /* 0x2C98 */
    float nextHitTime;              /* 0x2C9C */
    float time;                     /* 0x2CA0 since the beam has faded out */
} EnergyRayLongBeam;

typedef struct EnergyRayShortBeam {
    EgoFloat4 points[64];
    EgoTask damageTask;             /* 0x0400 */
    EgoTask motionTask;             /* 0x0418 */
    TrailAttachment emitter;        /* 0x0430 end points of the beam in the last frames */
    TrailEffect laser;              /* 0x0540 */
    EgoVec hitScale[BEAM_HITS];     /* 0x0EA0 the hits belong to the damage task */
    EgoStdMat hitMats[BEAM_HITS];   /* 0x1080 */
    EgoNdPart hitParts[BEAM_HITS];  /* 0x1DA0 */
    EgoVec hitPos[BEAM_HITS];       /* 0x27A0 */
    EgoVec scale;                   /* 0x2980 */
    EgoIVec rotation;               /* 0x29B0 */
    EgoStdMat transform;            /* 0x29E0 */
    int spin[3];                    /* 0x2B30 added to `rotation` every frame */
    int damageState;                /* 0x2B3C 1: the ray hits */
    int state;                      /* 0x2B40 of the motion task */
    int hits;                       /* 0x2B44 */
    float damageTime;               /* 0x2B48 */
    float nextHitTime;              /* 0x2B4C */
    float time;                     /* 0x2B50 since the beam has faded out */
} EnergyRayShortBeam;

#if defined(__R5900__)
typedef char EnergyRayBeamLayouts[
    offsetof(EnergyRayLongBeam, emitter.samples) == 0x460 && offsetof(EnergyRayLongBeam, laser.gapOpacity) == 0xE78 &&
    offsetof(EnergyRayLongBeam, hitScale) == 0xEA0 && offsetof(EnergyRayLongBeam, hitPos) == 0x27A0 &&
    offsetof(EnergyRayLongBeam, transform) == 0x29E0 && offsetof(EnergyRayLongBeam, time) == 0x2CA0 &&
    offsetof(EnergyRayShortBeam, transform) == 0x29E0 && offsetof(EnergyRayShortBeam, time) == 0x2B50 ? 1 : -1];
#endif

#endif
