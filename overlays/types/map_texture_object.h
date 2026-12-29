#ifndef OVERLAYS_TYPES_P2TEXOBJ_H
#define OVERLAYS_TYPES_P2TEXOBJ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct P2TexObj {
    union {
        u16 h[4];
        u_long64 tex0;
    } t;                       /* 0x000 */
    u8 pad008[0x78];
    float m80[4][4];           /* 0x080 */
    float mC0[4][4];           /* 0x0C0 */
    u8 pad100[0x11A];
    s16 h21A;                  /* 0x21A */
    u8 pad21C[4];
    P2Param *prm;              /* 0x220 */
    u8 pad224[0x9C];
    float m2C0[4][4];          /* 0x2C0 */
    u8 pad300[0xA8];
    void *heap;                /* 0x3A8 */
} P2TexObj;

#endif
