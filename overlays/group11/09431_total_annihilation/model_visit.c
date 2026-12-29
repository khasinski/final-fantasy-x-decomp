#include "shared/ego/node/short_visit.h"
#include "ffx/model_draw.h"
#include "shared/battle/resident_api.h"

typedef struct EgoOmd {
    EgoClass *klass;              /* 0x00 */
    struct EgoOmd *prev;   /* 0x04 */
    struct EgoOmd *next;   /* 0x08 */
    struct EgoOmd *tail;   /* 0x0C */
    struct EgoOmd *head;   /* 0x10 */
    struct EgoOmd *parent; /* 0x14 */
    u16 child_count;          /* 0x18 */
    u8 visit_id;              /* 0x1A */
    u8 b1B;                   /* 0x1B */
    u8 *p1C;                  /* 0x1C */
    u8 *p20;                  /* 0x20 */
    u32 rgba24;               /* 0x24 */
} EgoOmd;

typedef struct Visit209E8 {
    EgoOmd *node;
    u8 visited;
    u8 visit_id;
} Visit209E8;

typedef struct DrawCtx209F0 {
    s32 w00;                  /* 0x00 (sp+64) */
    void *p04;                /* 0x04 (sp+68) */
    u16 h08;                  /* 0x08 (sp+72) */
    u16 pad0A;                /* 0x0A */
    s32 w0C;                  /* 0x0C (sp+76) */
    u64 d10;                  /* 0x10 (sp+80) */
    u32 rgba18;               /* 0x18 (sp+88) */
    s32 w1C;                  /* 0x1C (sp+92) */
    void *p20;                /* 0x20 (sp+96) */
    void *p24;                /* 0x24 (sp+100) */
    void *p28;                /* 0x28 (sp+104) */
    void *p2C;                /* 0x2C (sp+108) */
    u32 pad30;                /* 0x30 (sp+112) */
    void *p34;                /* 0x34 (sp+116) */
    void *p38;                /* 0x38 (sp+120) */
    void *p3C;                /* 0x3C (sp+124) */
    s32 w40;                  /* 0x40 (sp+128) */
    s32 w44;                  /* 0x44 (sp+132) */
    u8 pad48[0x20];           /* 0x48..0x67 */
} DrawCtx209F0;

extern void *g_ego_packet_ptr;
extern float g_ego_world_screen_mtx[16];
extern void *g_SgPacketPtr;

void EgoOmd_free(void *msg)
{
}

void EgoOmd_visit(Visit209E8 *it)
{
    float mtx[4][4];
    DrawCtx209F0 dctx;
    EgoOmd *root = it->node;
    EgoOmd *n;

    if (root->visit_id == it->visit_id) {
        it->visited = 0;
    } else {
        n = root->head;
        while (n != root) {
            it->node = n;
            n = n->next;
            it->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)it);
        }
        it->node = root;
        root->visit_id = it->visit_id;
        it->visited = 1;
    }

    if (it->visited & 1) {
        EgoOmd *cur = it->node;
        u8 *p20 = cur->p20;

        dctx.w00 = 28;
        dctx.w1C = 0;
        dctx.p38 = p20 + *(u32 *)(p20 + 8);
        dctx.h08 = *(u16 *)(p20 + 22);
        dctx.p3C = p20 + *(u32 *)(p20 + 12);
        dctx.w0C = 0;
        dctx.p04 = g_SgPacketPtr;
        dctx.rgba18 = cur->rgba24;
        dctx.d10 = 0;
        dctx.w40 = 0;
        sceVu0MulMatrix(mtx, g_ego_world_screen_mtx, cur->p1C + 0xA0);

        dctx.p20 = mtx;
        dctx.p34 = g_ego_packet_ptr;
        dctx.w44 = 0;
        dctx.p24 = mtx;
        dctx.p28 = mtx;
        dctx.p2C = mtx;
        g_ego_packet_ptr = op1_md_draw((OmdH *)p20, (OpMdDrawReq *)&dctx);
    }
}
