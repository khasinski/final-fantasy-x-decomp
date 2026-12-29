#ifndef OVL_09536_SHADE_PULSE_H
#define OVL_09536_SHADE_PULSE_H

#include "shared/sound/sound_and_fade.h"

/* Darkens or colors a target and takes the shade back later. */
typedef struct {
    float inner[3];             /* 0x00 */
    float outer[3];             /* 0x0C */
    int inDuration;             /* 0x18 */
    int inDelay;                /* 0x1C */
    int outDuration;            /* 0x20 */
    int outDelay;               /* 0x24 */
    int target;                 /* 0x28 */
    int endWait;                /* 0x2C */
    u16 flags;                  /* 0x30 0x8000: finished */
} TargetShadePulse;

extern TargetShadePulse *g_last_target_shade_pulse;

#endif
