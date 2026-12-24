#ifndef FFX_09464_EFFECT_H
#define FFX_09464_EFFECT_H

#include "ego_init.h"

/* Thrown object: flies to the target, then falls to the ground (EgoTrwGdHit). */
typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 velocity;         /* 0x20 */
    float factors[2];           /* 0x30 */
    u8 pad38[0xC];
    u16 finished;               /* 0x44 */
    u16 pad46;
    u16 triggered;              /* 0x48 */
    u8 pad4A[6];
} EffectMotion;

typedef struct {
    EgoNdPart trail;
    EgoVec position, scale;             /* 0x100 */
    EgoStdMat transform;                /* 0x160 */
    EgoTask task;                       /* 0x2B0 */
    EgoOmd mesh;                        /* 0x2C8 */
    EgoVec meshPosition, meshScale;     /* 0x2F0 */
    EgoIVec meshRotation;               /* 0x350 */
    EgoIVec spin;                       /* 0x380 */
    EgoStdMat meshTransform;            /* 0x3B0 */
    EffectMotion motion;                /* 0x500 */
    EgoFloat4 target;                   /* 0x550 */
    s16 phase;                          /* 0x560 */
    u8 pad562[0xE];
    EgoNdPart hitEffect;                /* 0x570 */
    EgoVec hitPosition;                 /* 0x670 */
    EgoIVec hitRotation;                /* 0x6A0 */
    EgoStdMat hitTransform;             /* 0x6D0 */
    float elapsed;                      /* 0x820 */
    float speed;                        /* 0x824 result of the throw */
    u8 pad828[0x20];
} Work09464;

extern EgoVec g_target_pos;               /* position of the target */
extern EgoVec g_hit_effect_scale;               /* scale 2 */
extern Work09464 g_seed_shot;
void ronso_seed_cannon_shot_start(Work09464 *);

#endif
