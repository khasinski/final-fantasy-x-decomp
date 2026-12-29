#ifndef FFX_BLUR_TRACK_H
#define FFX_BLUR_TRACK_H

#include "common.h"

/* Sg_Blur receives both endpoints. After the last sample, bit 0
 * allows the completion callback to keep the task alive. */
typedef struct BlurTrack BlurTrack;
typedef void (*BlurFinish)(BlurTrack *);
struct BlurTrack {
    BlurFinish onFinish;
    int start, end;
    int delay;
    int remaining, duration;
    u16 flags;
};

/* DEBT(ORDER): Preserve the integer zero store before the blur parameters. */
static inline void ClearBlurCallback(BlurTrack *blur)
{
    __builtin_memset(&blur->onFinish, 0, sizeof(blur->onFinish));
}

#endif
