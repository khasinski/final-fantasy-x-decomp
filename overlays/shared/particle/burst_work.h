#ifndef OVL_09726_MULTI_HIT_BURST_H
#define OVL_09726_MULTI_HIT_BURST_H

#include "shared/ego/task_and_control_init.h"

/* One hit of an overdrive that strikes several times (Rolling Thunder, Heat Blaster): the strike at the target and, a moment
 * later, a second particle. State 255 means that the slot is free. */
typedef struct MultiHitBurst {
    EgoTask task;
    u8 pad018[8];
    EgoNdPart strike;           /* 0x020 */
    EgoNdPart burst;            /* 0x120 */
    EgoVec strikePosition;      /* 0x220 */
    EgoVec burstPosition;       /* 0x250 */
    EgoVec strikeScale;         /* 0x280 */
    EgoVec burstScale;          /* 0x2B0 */
    EgoStdMat strikeTransform;  /* 0x2E0 */
    EgoStdMat burstTransform;   /* 0x430 */
    float time;                 /* 0x580 seconds */
    float size;                 /* 0x584 */
    int w588;
    int state;                  /* 0x58C */
    EgoChr *target;             /* 0x590 */
    EgoSe se;                   /* 0x594 */
} MultiHitBurst;

#if defined(__R5900__)
typedef char MultiHitBurstLayout[
    offsetof(MultiHitBurst, strikePosition) == 0x220 && offsetof(MultiHitBurst, time) == 0x580 &&
    offsetof(MultiHitBurst, se) == 0x594 ? 1 : -1];
#endif

extern int ego_chr_is_flying(int id);
extern void EgoSe_detach(void *);
extern void EgoSe_free(void *);

static __inline__ void ego_se_detach(EgoSe *se)
{
    EgoSe *m = se;
    EgoSe_detach(&m);
}

static __inline__ void ego_se_free(EgoSe *se)
{
    EgoSe *m = se;
    EgoSe_free(&m);
}

/* Frees both particles with their transforms and the sound, ends the task and gives the slot back. */
static __inline__ void multi_hit_burst_end(EgoTaskCall *call, MultiHitBurst *burst)
{
    ego_vec_detach(&burst->strikePosition);
    ego_vec_free(&burst->strikePosition);
    ego_vec_detach(&burst->strikeScale);
    ego_vec_free(&burst->strikeScale);
    ego_std_mat_detach(&burst->strikeTransform);
    ego_std_mat_free(&burst->strikeTransform);
    ego_vec_detach(&burst->burstPosition);
    ego_vec_free(&burst->burstPosition);
    ego_vec_detach(&burst->burstScale);
    ego_vec_free(&burst->burstScale);
    ego_std_mat_detach(&burst->burstTransform);
    ego_std_mat_free(&burst->burstTransform);
    ego_se_detach(&burst->se);
    ego_se_free(&burst->se);
    ego_task_unlink(call->task);
    burst->state = 255;
}

#endif
