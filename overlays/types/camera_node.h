#ifndef OVERLAYS_TYPES_OVL09114CAMNODE1280_H
#define OVERLAYS_TYPES_OVL09114CAMNODE1280_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct Ovl09114CamNode1280 {
    Ovl09114Vtbl1280 *vtbl;            /* 0x00 */
    u8 pad4[4];
    struct Ovl09114CamNode1280 *next;  /* 0x08 */
    u8 padC[4];
    struct Ovl09114CamNode1280 *child; /* 0x10 */
    u8 pad14[6];
    u8 tick;                           /* 0x1A */
    u8 pad1B[5];
    float vec20[4];                    /* 0x20 (base + 0x00) */
    float vec30[4];                    /* 0x30 (base + 0x10) */
    float vec40[4];                    /* 0x40 (base + 0x20) */
    float vec50[4];                    /* 0x50 (base + 0x30) */
    float vec60[2];                    /* 0x60 (base + 0x40) */
    float unk68;                       /* 0x68 */
    float unk6C;                       /* 0x6C */
    float unk70[3];                    /* 0x70 */
    float unk7C;                       /* 0x7C */
    float unk80[3];                    /* 0x80 */
    float unk8C;                       /* 0x8C */
    s16 unk90[6];                      /* 0x90 */
    s16 unk9C;                         /* 0x9C */
    u8 pad9E[2];
    float unkA0[4];                    /* 0xA0 (base + 0x80) */
    float unkB0;                       /* 0xB0 (base + 0x90) */
    float unkB4;                       /* 0xB4 */
    u8 padB8[0x14];
    float unkCC;                       /* 0xCC */
    u8 padD0[0xC];
    float unkDC;                       /* 0xDC */
    u8 padE0[0xC];
    float unkEC;                       /* 0xEC */
    u8 padF0[0xC];
    float unkFC;                       /* 0xFC */
    float unk100[4];                   /* 0x100 */
    float unk110[4];                   /* 0x110 */
    float unk120;                      /* 0x120 */
    float unk124;                      /* 0x124 */
    Ovl09114VecNode1280 *unk128;       /* 0x128 */
    Ovl09114VecNode1280 *unk12C;       /* 0x12C */
    u32 unk130;                        /* 0x130 */
    void *unk134;                      /* 0x134 */
    u8 unk138;                         /* 0x138 */
    u8 unk139;                         /* 0x139 */
    u8 unk13A;                         /* 0x13A */
    u8 unk13B;                         /* 0x13B */
} Ovl09114CamNode1280;

#endif
