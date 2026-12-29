#ifndef OVERLAYS_TYPES_OVL09494WORK_09437_H
#define OVERLAYS_TYPES_OVL09494WORK_09437_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x260];
    Sub260 s260;    /* 0x260..0x340 */
    u8 pad340[0x1810];
    u8 f1B50[0x30]; /* 0x1B50 */
    Vec4 v1B80;     /* 0x1B80 */
    Vec4 v1B90;     /* 0x1B90 */
    Vec4 v1BA0;     /* 0x1BA0 */
    u8 pad1BB0[0x60];
    Vec4 v1C10;     /* 0x1C10 */
    Vec4 v1C20;     /* 0x1C20 */
    u8 pad1C30[0x1A0];
    u8 f1DD0[0x140];/* 0x1DD0 */
    float f1F10;    /* 0x1F10 */
    int w1F14;      /* 0x1F14 */
} Ovl09494Work_09437;

#endif
