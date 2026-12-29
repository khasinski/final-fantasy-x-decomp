#ifndef FFX_EFFECT_CHARACTER_H
#define FFX_EFFECT_CHARACTER_H

#include "shared/ego/ego.h"

#ifndef FFX_TYPES_CHR_H
typedef struct Chr Chr;
#endif

typedef struct P5Vec {
    float x, y, z, w;
} __attribute__((aligned(16))) P5Vec;

/* Transform node bound to a battle character (same 0xA0 world matrix prefix as EgoStdMat). */
typedef struct EgoChrOrigin EgoChrOrigin;

/* Short visit message passed to the bound origin node's visit handler. */
typedef struct EgoChrOriginVisit {
    EgoChrOrigin *org;
    u8 pad04;
    u8 mark;
} EgoChrOriginVisit;

struct EgoChrOrigin {
    EgoClass *klass;
    u8 pad04[0x9C];
    P5Vec world[4];      /* 0xA0: passed to Ch_SetOrgMatrix; world[3] (0xD0) passed to MsSetChrPos */
};

/* EgoChr.flags */
enum EgoChrFlag {
    EGO_CHR_MODEL_ONLY = 1,           /* a Chr model without a battle character */
    EGO_CHR_HIDE_AFTER_FADE = 2,      /* after hideDelay frames */
    EGO_CHR_MOVE = 4,                 /* reach moveTarget when the motion ends */
    EGO_CHR_FOLLOW = 8,               /* approach moveTarget by a ratio per frame */
    EGO_CHR_ORG_MATRIX = 0x10,        /* follows the matrix of org */
    EGO_CHR_LOOP_MOTION = 0x20,       /* start loopMotion when a motion ends */
    EGO_CHR_BOUNCE = 0x40,
    EGO_CHR_FROM_HANDLE = 0x80,
    EGO_CHR_MOTION_PLAYING = 0x100,
    EGO_CHR_SEQUENCE_SET = 0x200,
    EGO_CHR_BOUNCE_LANDED = 0x400,    /* set at each contact with the ground */
    EGO_CHR_DRAW_FLAGS_SAVED = 0x800
};

typedef struct EgoChr {
    EgoClass *klass;             /* EgoChr (09047 D_01B02650) */
    u8 pad04[0x1C];
    P5Vec moveFrom;              /* 0x20 */
    P5Vec moveTarget;            /* 0x30 */
    float scale[3];              /* 0x40: saved Ch scale */
    u8 pad4C[4];
    EgoChrOrigin *org;           /* 0x50 */
    int id;                      /* 0x54: battle character id (Ms* API) */
    sptr chr;                    /* 0x58: handle, a Chr * */
    int hideDelay;               /* 0x5C */
    u32 moveFramesLeft;          /* 0x60: frames left, starts as the length of the motion */
    int loopMotion;              /* 0x64 */
    u32 gravity;                 /* 0x68: saved MsSetChrGravity result, ~0 = none */
    int i6C;                     /* 0x6C */
    int endMotion;               /* 0x70: MsEffectEndMotion value */
    float moveFrames;            /* 0x74 */
    float followRatio;           /* 0x78 */
    float bounceSpeed;           /* 0x7C */
    float bounceGravity;         /* 0x80 */
    float bounceStart;           /* 0x84 */
    float bounceKeep;            /* 0x88 */
    float bounceDrag;            /* 0x8C */
    float savedRot;              /* 0x90 */
    u16 flags;                   /* 0x94: EGO_CHR_*; bit0 = attached to a Chr model instead of the Ms character */
    u16 bouncesLeft;             /* 0x96 */
    u16 moveDelay;               /* 0x98 */
    u8 pad9A[6];
} EgoChr;

/* One script argument word passed to an EgoChr command handler. */
typedef union EgoChrArg {
    int i;
    float f;
    u8 b;
    u8 bb[4];
    u16 h;
    void *p;
    float *fp;
    int *ip;
    P5Vec *v;
    EgoChrOrigin *org;
    Chr *chr;
} EgoChrArg;

/* Argument block passed to an EgoChr command handler. */
typedef struct EgoChrArgs {
    EgoChr *character;
    EgoChrArg arg[7];
} EgoChrArgs;

#endif
