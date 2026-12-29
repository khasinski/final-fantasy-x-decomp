#ifndef OVERLAYS_TYPES_P2PARAM_H
#define OVERLAYS_TYPES_P2PARAM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct P2Param {
    u8 pad00[0x30];
    float v30[3];      /* 0x30 */
    float scale;       /* 0x3C */
    float sx;          /* 0x40 */
    float sy;          /* 0x44 */
    float sz;          /* 0x48 */
    u8 pad4C[0x44];
    float v90[4];      /* 0x90 */
    u8 padA0[0x1C];
    void *buf;         /* 0xBC */
} P2Param;

#endif
