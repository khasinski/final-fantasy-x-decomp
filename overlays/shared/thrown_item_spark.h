#ifndef OVL_09286_SCENE_H
#define OVL_09286_SCENE_H

#include "shared/battle/effect_types.h"

typedef struct {
    P8Vec targetPos;    /* 0x00 */
    P8Vec startPos;     /* 0x10 */
    float progress;     /* 0x20 */
    int delay;          /* 0x24 */
    int casterId;       /* 0x28 */
} ThrownItemArc;

#if defined(__R5900__)
typedef char check_09286_layout[
    offsetof(ThrownItemArc, startPos) == 0x10 &&
    offsetof(ThrownItemArc, progress) == 0x20 &&
    offsetof(ThrownItemArc, delay) == 0x24 &&
    offsetof(ThrownItemArc, casterId) == 0x28 ? 1 : -1];
#endif

#endif /* OVL_09286_SCENE_H */
