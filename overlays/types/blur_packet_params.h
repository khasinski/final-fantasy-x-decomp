#ifndef OVERLAYS_TYPES_BLURPKTPARAMS_H
#define OVERLAYS_TYPES_BLURPKTPARAMS_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct BlurPktParams {
    u32 col[4];      /* 0x00 */
    BlurVec2 pos;    /* 0x10 */
    float pad18[2];  /* 0x18 */
    unsigned long frame; /* 0x20 */
    unsigned long alpha; /* 0x28 */
    unsigned long xyoff; /* 0x30 */
    float zoom;      /* 0x38 */
    u32 pad3C;       /* 0x3C */
    u32 pkt;         /* 0x40 */
    u8 pad44[28];    /* 0x44 */
    u8 ctx;          /* 0x60 */
    u8 pad61[15];    /* 0x61 */
} BlurPktParams;

#endif
