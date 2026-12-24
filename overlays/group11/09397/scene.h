#ifndef OVL_09397_SCENE_H
#define OVL_09397_SCENE_H

#include "common.h"

typedef struct {
    u8 pad0000[0x1444];
    int hsvFrames;    /* 0x1444 */
    float uvScroll;   /* 0x1448 */
    s32 uvFadeIn;     /* 0x144C */
    s32 uvFadeInMax;  /* 0x1450 */
    s32 uvFadeOut;    /* 0x1454 */
    s32 uvFadeOutMax; /* 0x1458 */
} DissolveDeathWork;

#if defined(__R5900__)
typedef char check_09397_layout[
    offsetof(DissolveDeathWork, hsvFrames) == 0x1444 &&
    offsetof(DissolveDeathWork, uvScroll) == 0x1448 ? 1 : -1];
#endif

#endif /* OVL_09397_SCENE_H */
