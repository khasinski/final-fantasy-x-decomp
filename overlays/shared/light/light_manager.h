#ifndef OVL_09524_LIGHT_MGR_H
#define OVL_09524_LIGHT_MGR_H

#include "shared/battle/effect_types.h"

/* A direction (pitch and yaw) or a color on its way from `start` to `end`. */
typedef struct LightFade {
    float cur[4];
    float start[4];             /* 0x10 */
    float end[4];               /* 0x20 */
    int timer;                  /* 0x30 frames left */
    int duration;               /* 0x34 */
    u8 pad38[8];
} LightFade;

/* The three lights of the map and the ambient color (color[3]) during an effect. */
typedef struct LightMgr {
    LightFade dir[3];
    LightFade color[4];         /* 0x0C0 */
    float originalAngles[3][4]; /* 0x1C0 */
    float originalDir[3][4];    /* 0x1F0 */
    float originalColor[4][4];  /* 0x220 */
    P8Task *task;               /* 0x260 */
} LightMgr;

#if defined(__R5900__)
typedef char LightMgrLayout[
    sizeof(LightFade) == 0x40 && offsetof(LightMgr, color) == 0xC0 &&
    offsetof(LightMgr, originalDir) == 0x1F0 && offsetof(LightMgr, task) == 0x260 ? 1 : -1];
#endif

extern void effect_light_mgr_init(LightMgr *);
extern void effect_light_mgr_restore(LightMgr *);
extern void effect_light_mgr_set_dir(LightMgr *, int, float *, int);
extern void effect_light_mgr_set_color(LightMgr *, int, float *, int);
extern void effect_light_mgr_task(P8Task *);

#endif
