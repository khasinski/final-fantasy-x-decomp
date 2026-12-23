#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct Obj35A8 {
    u8 pad00[0x18];
    u32 w18;            /* 0x18 */
    u8 pad1C[0x14];
    float w30;          /* 0x30 */
    u8 pad34[0x10];
    s32 w44;            /* 0x44 */
    u8 pad48[0x8];
    u8 sub50[0x78];     /* 0x50 */
    u8 bC8;             /* 0xC8 */
    u8 bC9;             /* 0xC9 */
    u8 bCA;             /* 0xCA */
    u8 bCB;             /* 0xCB */
} Obj35A8;

extern u8 g_sym_0a58[];
extern u8 draws_sword_chr_glow_task[];

extern void EgoChrOvr_build_mdc(void *msg);
extern void EgoChrOvr_init(void *msg);

typedef struct Msg35A8 {
    void *p00;
    void *p04;
    s32 w08;
    s32 w0C;
    void *p10;
} Msg35A8;

static __inline__ void call_d050(void *p0, void *p1, void *p2)
{
    void *m[3];
    m[0] = p0;
    m[1] = p1;
    m[2] = p2;
    EgoTask_init(m);
}

static __inline__ void call_d458(void *p0, void *p1)
{
    void *m[2];
    m[0] = p0;
    m[1] = p1;
    EgoTaskTag_push_back(m);
}

static __inline__ void call_4990(void *p0, void *p1, s32 p2, s32 p3, void *p4)
{
    Msg35A8 m;
    m.w0C = p3;
    m.p04 = p1;
    m.p00 = p0;
    m.w08 = p2;
    m.p10 = p4;
    EgoChrOvr_init(&m);
}

static __inline__ void call_4798(void *p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7)
{
    struct {
        void *p0;
        s32 p1;
        s32 p2;
        s32 p3;
        s32 p4;
        s32 p5;
        s32 p6;
        s32 p7;
    } m;
    m.p0 = p0;
    m.p1 = p1;
    m.p2 = p2;
    m.p3 = p3;
    m.p4 = p4;
    m.p5 = p5;
    m.p6 = p6;
    m.p7 = p7;
    EgoChrOvr_build_mdc(&m);
}

void draws_sword_chr_glow_start(Obj35A8 *a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    void *sub = a0->sub50;

    call_d050(a0, draws_sword_chr_glow_task, a0);
    call_d458(g_sym_0a20, a0);
    call_4990(sub, g_sym_0a58, a1, a2, op_oef2_a_get(g_ptr_0618, 2, 10));
    call_4798(sub, a3, a4, 0x000F0000, 0x000BB800, 2, g_SgPacketPtr, 1);

    a0->w44 = a1;
    a0->bC8 = 0x40;
    a0->bC9 = 0x20;
    a0->bCA = 0x8C;
    a0->bCB = 0;
    a0->w30 = 0.0f;
    a0->w18 = 0;
}
