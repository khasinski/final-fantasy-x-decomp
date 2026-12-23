#include "ffx/shape_animation.h"
#include "p8_particle_setup.h"
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x20];
    s32 w20;            /* 0x20 (32) */
    s32 w24;            /* 0x24 (36) */
    s32 w28;            /* 0x28 (40) */
} Sub4BE0_B;

typedef struct {
    u8 pad00[0xD0];
    float vD0[4];       /* 0xD0 (208) */
    u8 padE0[0x64];
    u8 *p144;           /* 0x144 (324) */
    Sub4BE0_B *p148;    /* 0x148 (328) */
} Arg4BE0;

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x018 (24) */
    u32 pad1C;
    s32 timer;          /* 0x020 (32) */
    u8 pad24[0x08];
    ShapeAnimation *animation;            /* 0x02C (44) */
    Arg4BE0 *p30;       /* 0x030 (48) */
    u8 pad34[0x10C];
    u8 sub140[0x20];    /* 0x140 (320) */
    float v160[4];      /* 0x160 (352) */
    u8 sub170[0x20];    /* 0x170 (368) */
    float v190[4];      /* 0x190 (400) */
    u8 sub1A0[0x20];    /* 0x1A0 (416) */
    s32 w1C0;           /* 0x1C0 (448) */
    s32 w1C4;           /* 0x1C4 (452) */
    s32 w1C8;           /* 0x1C8 (456) */
    u32 pad1CC;
    u8 sub1D0[0x10];    /* 0x1D0 (464) */
} Obj4BE0;

extern u8 razzia_lance_trail_task[];
extern struct Oef2Hdr *g_val_0500;

extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void func_01B0B7B0(void *msg);
extern void func_01B0BC80(void *msg);
extern void func_01B0C938(void *msg);

void razzia_lance_trail_start(Obj4BE0 *o, Arg4BE0 *a1, s32 a2)
{
    void *m0[3];              /* sp+0x00 */
    void *m1[6];              /* sp+0x10 */
    void **p1;

    m0[0] = o;
    m0[1] = razzia_lance_trail_task;
    m0[2] = o;
    EgoTask_init(m0);

    m0[0] = g_sym_08d0;
    m0[1] = o;
    EgoTaskTag_push_back(m0);

    m0[0] = o->sub140;
    m0[1] = g_sym_08e8;
    func_01B0B7B0(m0);
    sceVu0CopyVector(o->v160, a1->vD0);

    m0[0] = o->sub170;
    m0[1] = g_sym_08e8;
    func_01B0B7B0(m0);
    sceVu0CopyVector(o->v190, a1->p144 + 0x20);

    o->v190[3] *= 350.0f;
    m0[0] = o->sub1A0;
    m0[1] = g_sym_08e8;
    func_01B0BC80(m0);

    o->w1C0 = a1->p148->w20 + 0x8000;
    o->w1C4 = a1->p148->w24;
    o->w1C8 = a1->p148->w28;

    p1 = m1;
    m1[0] = o->sub1D0;
    p1[1] = g_sym_08e8;
    p1[2] = g_sym_06c0;
    m1[3] = o->sub140;
    m1[4] = o->sub1A0;
    m1[5] = o->sub170;
    func_01B0C938(p1);

    o->p30 = a1;
    o->animation = op_oef2_a_get(g_val_0500, 9, 0);
    o->state = 0;
    o->timer = (1 - a2) * 15;
}
