#ifndef OVL_09468_NODE_H
#define OVL_09468_NODE_H

#include "ffx/types.h"
#include "shared/ego/effect_scheduler.h"
#include "ffx/particle_step.h"

/* Particle that is drawn before the overdrive window texture (op_func_before_wot_set). It is an EgoNdPart up to `delay`. */
typedef struct EgoWotPart {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 scale;            /* 0x20 */
    EgoFloat4 startColor;       /* 0x30 */
    EgoFloat4 targetColor;      /* 0x40 */
    EgoStdMat *transform;       /* 0x50 */
    HeapMgr *heap;       /* 0x54 */
    u8 pad58[8];
    Slot80 particle;            /* 0x60 */
    PartCallback *partCallbacks; /* 0xE0 */
    s16 remaining;              /* 0xE4 */
    s16 duration;               /* 0xE6 */
    u32 flags;                  /* 0xE8; 1: color fade, 2: hidden, 4: finished */
    int delay;                  /* 0xEC */
    s32 callbackId;             /* 0xF0 */
    int unkF4;
    void *context;              /* 0xF8 */
} EgoWotPart;

typedef struct { EgoWotPart *part; } EgoWotPartRef;
typedef struct { EgoWotPart *part; int value; } EgoWotPartControl;
typedef struct { EgoWotPart *part; EgoFloat4 *target; u16 frames; } EgoWotPartFade;
typedef struct {
    EgoWotPart *part;
    EgoNode *parent;
    EgoStdMat *transform;
    EgoPartRes *res;
    HeapMgr *heap;
    int index;
} EgoWotPartInit;

#endif
