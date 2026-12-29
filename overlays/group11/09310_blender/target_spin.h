#ifndef FFX_09310_SCENE_H
#define FFX_09310_SCENE_H

#include "shared/battle/effect_types.h"

/* Per-target spin state of Blender (09310, 0x90 bytes). */
typedef struct {
    float mtx[3][4];            /* 0x00: upper 3 rows of target org matrix */
    float pos[4];               /* 0x30: row 3 (position) */
    float rot[4];               /* 0x40 */
    float base[4];              /* 0x50 */
    float ang[4];               /* 0x60 */
    float off[4];               /* 0x70 */
    float speed;                /* 0x80 */
    int timer;                  /* 0x84 */
    u8 pad88[0x08];
} BlenderTargetSpin;

#if defined(__R5900__)
typedef char BlenderTargetSpinLayout[
    offsetof(BlenderTargetSpin, pos) == 0x30 &&
    offsetof(BlenderTargetSpin, rot) == 0x40 &&
    offsetof(BlenderTargetSpin, speed) == 0x80 &&
    offsetof(BlenderTargetSpin, timer) == 0x84 &&
    sizeof(BlenderTargetSpin) == 0x90 ? 1 : -1];
#endif

#endif
