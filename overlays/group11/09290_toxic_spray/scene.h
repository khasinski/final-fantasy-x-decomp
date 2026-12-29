#ifndef OVL_09290_SCENE_H
#define OVL_09290_SCENE_H

#include "shared/battle/effect_types.h"

typedef struct {
    float targetPos[4]; /* 0x00 */
    float startPos[4];  /* 0x10 */
    float progress;     /* 0x20 */
    int splashTimer;    /* 0x24 */
    int delay;          /* 0x28 */
} ToxicSprayArc;

#if defined(__R5900__)
typedef char check_09290_layout[
    offsetof(ToxicSprayArc, startPos) == 0x10 &&
    offsetof(ToxicSprayArc, progress) == 0x20 &&
    offsetof(ToxicSprayArc, splashTimer) == 0x24 &&
    offsetof(ToxicSprayArc, delay) == 0x28 ? 1 : -1];
#endif

#endif /* OVL_09290_SCENE_H */
