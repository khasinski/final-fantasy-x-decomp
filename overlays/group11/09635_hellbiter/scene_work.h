#ifndef OVL_09635_SCENE_H
#define OVL_09635_SCENE_H

#include "shared/sound/sound_and_fade.h"

typedef struct {
    u8 pad0000[0x1A60];
    P8Fade fade;                /* 0x1A60 */
} HellbiterWork;

extern HellbiterWork *g_scene_work;

extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

#endif
