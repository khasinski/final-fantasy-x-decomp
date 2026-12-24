#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u32 flags;      /* 0x00 */
    u32 f04;        /* 0x04 */
    u32 off08;      /* 0x08 */
    u32 off0C;      /* 0x0C */
    u8 pad10[0x06]; /* 0x10 */
    u16 h16;        /* 0x16 */
} MdHdr141E8;

typedef struct {
    u8 pad00[0x1C];
    u8 *p1C;
    MdHdr141E8 *p20;
    u32 f24;
} Node141E8;

typedef struct {
    Node141E8 *node;
    u8 flags;
} Msg141E8;

typedef struct {
    u32 f00;   /* 0x50 */
    u32 f04;   /* 0x54 */
    u16 f08;   /* 0x58 */
    u16 pad0A; /* 0x5A */
    u32 f0C;   /* 0x5C */
    unsigned long f10; /* 0x60 */
    u32 f18;   /* 0x68 */
    u32 f1C;   /* 0x6C */
    void *f20; /* 0x70 */
    void *f24; /* 0x74 */
    void *f28; /* 0x78 */
    void *f2C; /* 0x7C */
    u32 f30;   /* 0x80 */
    void *f34; /* 0x84 */
    void *f38; /* 0x88 */
    void *f3C; /* 0x8C */
    u32 f40;   /* 0x90 */
    u32 f44;   /* 0x94 */
    u8 pad48[0x28]; /* 0x98..0xC0 */
} DrawParam141E8;

extern void *g_ego_packet_ptr;
extern u8 g_ego_world_screen_mtx[];
extern u32 g_SgPacketPtr;
extern void EgoNode_visit(Msg141E8 *);
struct OpMdDrawReq;
extern void *op1_md_draw(void *a, struct OpMdDrawReq *req);

void EgoOmd_visit(register Msg141E8 *s0)
{
    EgoNode_visit(s0);
    if (!(s0->flags & 1)) {
        return;
    }
    {
        u8 mat[0x40];
        MdHdr141E8 *p;
        DrawParam141E8 dp;

        p = s0->node->p20;
        if (p->flags & 1) {
            dp.f00 = 0x80;
        } else {
            dp.f00 = 0;
        }
        if (!(p->flags & 2)) {
            dp.f00 |= 0x10;
        }
        dp.f08 = *(u16 *)((u8 *)p + 0x16); /* DEBT(CAST): -O0 requires explicit addiu; direct member access shrinks .text by 4B */
        dp.f1C = 0;
        dp.f38 = (u8 *)p + p->off08;
        dp.f3C = (u8 *)p + p->off0C;
        dp.f04 = g_SgPacketPtr;
        dp.f0C = 0;
        dp.f10 = 0;
        dp.f18 = *(u32 *)((u8 *)s0->node + 0x24); /* DEBT(CAST): -O0 requires explicit addiu; direct member access shrinks .text by 4B */
        dp.f40 = 0;
        sceVu0MulMatrix(mat, g_ego_world_screen_mtx, s0->node->p1C + 0xA0);
        dp.f20 = mat;
        dp.f44 = 0;
        dp.f24 = mat;
        dp.f28 = mat;
        dp.f2C = mat;
        dp.f34 = g_ego_packet_ptr;
        g_ego_packet_ptr = op1_md_draw(p, (struct OpMdDrawReq *)&dp);
    }
}
