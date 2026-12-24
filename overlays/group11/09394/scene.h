#ifndef OVL_09394_SCENE_H
#define OVL_09394_SCENE_H

#include "common.h"

typedef struct {
    u8 pad000[0xEA0];
    float uvScroll;      /* 0xEA0 */
    s32 fadeInFrames;    /* 0xEA4 */
    s32 fadeInDuration;  /* 0xEA8 */
    s32 fadeOutFrames;   /* 0xEAC */
    s32 fadeOutDuration; /* 0xEB0 */
    s32 moteTimer;       /* 0xEB4 */
    s32 moteMaxTimer;    /* 0xEB8 */
} Metamorphosis2Work;

#if defined(__R5900__)
typedef char check_09394_layout[
    offsetof(Metamorphosis2Work, uvScroll) == 0xEA0 &&
    offsetof(Metamorphosis2Work, moteTimer) == 0xEB4 ? 1 : -1];
#endif

#endif /* OVL_09394_SCENE_H */
