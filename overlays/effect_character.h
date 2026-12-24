#ifndef FFX_EFFECT_CHARACTER_H
#define FFX_EFFECT_CHARACTER_H

#include "ego.h"

#ifndef FFX_TYPES_CHR_H
typedef struct Chr Chr;
#endif

typedef struct P5Vec {
    float x, y, z, w;
} __attribute__((aligned(16))) P5Vec;

/* DEBT(NAME): object the effect script binds to a battle character (names offset-derived) */
typedef struct P5Org P5Org;

/* DEBT(NAME): message passed to the bound origin object's handler */
typedef struct P5Msg {
    P5Org *org;
    u8 b4;
    u8 b5;
} P5Msg;

struct P5Org {
    EgoClass *klass;
    u8 pad04[0x9C];
    u8 mtxA0[0x30];      /* 0xA0: passed to Ch_SetOrgMatrix */
    P5Vec posD0;         /* 0xD0: passed to MsSetChrPos */
};

typedef struct EgoChr {
    EgoClass *klass;     /* EgoChr (09047 D_01B02650) */
    u8 pad04[0x1C];
    P5Vec pos20;         /* 0x20 */
    P5Vec pos30;         /* 0x30 */
    float scale[3];      /* 0x40: saved Ch scale */
    u8 pad4C[4];
    P5Org *org;          /* 0x50 */
    int id;              /* 0x54: battle character id (Ms* API) */
    sptr chr;            /* 0x58: handle, a Chr * */
    int i5C;             /* 0x5C */
    u32 motion;          /* 0x60: motion frame count (MsEffectSetMotion) */
    int i64;             /* 0x64 */
    u32 gravity;         /* 0x68: saved MsSetChrGravity result, ~0 = none */
    int i6C;             /* 0x6C */
    int i70;             /* 0x70: MsEffectEndMotion value */
    float f74;           /* 0x74 */
    float f78;           /* 0x78 */
    float f7C;           /* 0x7C */
    float f80;           /* 0x80 */
    float f84;           /* 0x84 */
    float f88;           /* 0x88 */
    float f8C;           /* 0x8C */
    float f90;           /* 0x90 */
    u16 flags;           /* 0x94: bit0 = attached to a Chr model instead of the Ms character */
    u16 h96;             /* 0x96 */
    u16 h98;             /* 0x98 */
    u8 pad9A[6];
} EgoChr;

/* one script argument word */
typedef union P5Val {
    int i;
    float f;
    u8 b;
    u8 bb[4];
    u16 h;
    void *p;
    float *fp;
    int *ip;
    P5Vec *v;
    P5Org *org;
    Chr *chr;
} P5Val;

/* DEBT(NAME): argument block of a character command */
typedef struct P5Args {
    EgoChr *c;
    P5Val a[7];
} P5Args;

#endif
