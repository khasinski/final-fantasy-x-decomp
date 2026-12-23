#include "common.h"

#include "ovl_resident.h"
#include "../../types/VecNode5008.h"
#include "../../types/MtxNode5008.h"
#include "../../types/DrawNode5008.h"

typedef struct {
    u8 pad0[0x460];
    float f460[10][4];          /* 0x460 */
    u8 pad500[0x978];
    float fE78;                 /* 0xE78 */
    u8 padE7C[0x24];
    VecNode5008 fEA0[10];       /* 0xEA0 (stride 0x30) */
    MtxNode5008 f1080[10];      /* 0x1080 (stride 0x150) */
    DrawNode5008 f1DA0[10];     /* 0x1DA0 (stride 0x100) */
    VecNode5008 f27A0[10];      /* 0x27A0 (stride 0x30) */
    u8 pad2980[0x1BC];
    s32 f2C8C;                  /* 0x2C8C */
    s32 f2C90;                  /* 0x2C90 */
    s32 f2C94;                  /* 0x2C94 */
    float f2C98;                /* 0x2C98 */
    float f2C9C;                /* 0x2C9C */
} Obj5008_09647;
typedef Obj5008_09647 Obj5008;

typedef struct {
    void *task;
    Obj5008 *obj;
} TaskCtx5008;

extern s32 g_sym_0040;
extern void *g_sym_0668;
extern int g_sym_0680;
extern u8 g_sym_0800[];
extern u8 g_sym_0830[];
extern u8 g_sym_0a78[];
extern u8 g_sym_0ab8[];
extern u8 g_sym_0cb0[];
extern s32 g_sym_11e0;
extern u8 g_sym_14c8[];
extern u8 g_sym_7b58[];
extern void *g_sym_7b84;

extern void fn_01b12740(void *);
extern void fn_01b14e70(void *);

#define BASE30(s, i)  ((Obj5008 *)((i) * sizeof(VecNode5008) + (u8 *)(s)))
#define BASE150(s, i) ((Obj5008 *)((i) * sizeof(MtxNode5008) + (u8 *)(s)))
/* DEBT(ORDER): pointer addition flips addu v0,v0,s6 to addu v0,s6,v0 at 0x22c/0x310. */
#define BASE100(s, i) ((Obj5008 *)((uptr)((i) << 8) + (uptr)(s)))

typedef union {
    u8 b[4];
    void *p;
} AliasP5008;

#define SHARED_FN energy_ray_beam_damage_task
#include "shared/ovl_09194_01b05008_09194.inc.c"
#undef SHARED_FN
