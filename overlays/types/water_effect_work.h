#ifndef OVERLAYS_TYPES_OVL9124EFF_H
#define OVERLAYS_TYPES_OVL9124EFF_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x20];
    u8 b20[0x100];      /* 0x20 */
    u8 b120[0x20];      /* 0x120 = 288 */
    float f140;         /* 0x140 = 320 */
    float f144;         /* 0x144 = 324 */
    float f148;         /* 0x148 = 328 */
    float f14C;         /* 0x14C = 332 */
    u8 b150[0x20];      /* 0x150 = 336 */
    float f170;         /* 0x170 = 368 */
    float f174;         /* 0x174 = 372 */
    float f178;
    float f17C;
    u8 b180[0x150];     /* 0x180 = 384 */
    int w2D0;           /* 0x2D0 = 720 */
    u16 h2D4;           /* 0x2D4 = 724 */
} Ovl9124Eff;

#endif
