#ifndef OVL_09396_SCENE_H
#define OVL_09396_SCENE_H

#include "shared/color/color_track.h"
#include "shared/battle/effect_types.h"
#include "shared/draw/screen/screen_projection.h"

typedef struct {
    P8PObj shatter[6];         /* 0x000 */
    P8PObj hands[2];           /* 0x720 */
    P8Vec casterRot;           /* 0x980 */
    P8Vec casterPos;           /* 0x990 */
    ColorTrack flash;          /* 0x9A0 */
    u8 padA40[0x80];
    ScreenProjection zoomBlur; /* 0xAC0 */
    int finished;              /* 0xC00 */
    int whiteFadeDelay;        /* 0xC04 */
    int whiteFadeFrames;       /* 0xC08 */
} MindBlastWork;

#if defined(__R5900__)
typedef char check_09396_layout[
    offsetof(MindBlastWork, shatter[5]) == 0x5F0 &&
    offsetof(MindBlastWork, hands) == 0x720 &&
    offsetof(MindBlastWork, flash) == 0x9A0 &&
    offsetof(MindBlastWork, zoomBlur) == 0xAC0 &&
    offsetof(MindBlastWork, finished) == 0xC00 &&
    offsetof(MindBlastWork, whiteFadeDelay) == 0xC04 ? 1 : -1];
#endif

#endif /* OVL_09396_SCENE_H */
