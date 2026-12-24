#ifndef FFX_LIGHT_MGR_H
#define FFX_LIGHT_MGR_H

#include "common.h"

struct P8Task;

/* One light direction or light color that is faded from start to end. */
typedef struct LightSlot {
    float cur[4];
    float start[4];
    float end[4];
    int timer;                  /* 0x30 frames left */
    int duration;               /* 0x34 frames */
    u8 pad38[0x8];
} LightSlot;

/* Lights of the characters while an effect runs (effect_light_mgr_*). */
typedef struct LightMgr {
    LightSlot dir[3];           /* 0x000 pitch and yaw in radians */
    LightSlot col[4];           /* 0x0C0 three lights, ambient color */
    float orig_angles[3][4];    /* 0x1C0 pitch and yaw of orig_dir */
    float orig_dir[3][4];       /* 0x1F0 */
    float orig_col[4][4];       /* 0x220 */
    struct P8Task *task;        /* 0x260 */
    u8 pad264[0xC];
} LightMgr;

#if defined(__R5900__)
typedef char LightMgrLayout[
    sizeof(LightSlot) == 0x40 && offsetof(LightMgr, col) == 0xC0 && offsetof(LightMgr, orig_dir) == 0x1F0 &&
    offsetof(LightMgr, task) == 0x260 && sizeof(LightMgr) == 0x270 ? 1 : -1];
#endif

#endif
