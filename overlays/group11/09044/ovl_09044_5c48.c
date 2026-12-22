#include "common.h"
#include "ffx/mdc_model.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef unsigned long u_long64;

typedef struct F3aMat_09044_5c48 {
    float m[4][4];
} F3aMat_09044_5c48;

typedef struct F3aWork_09044_5c48 {
    u8 pad00[0x10];
    u_long64 u10;
    u32 u18;
    u32 u1C;
    u8 pad20[0x0C];
    void *p2C;
    u8 pad30[0x1C];
    u8 b4C;
    s8 b4D;
} F3aWork_09044_5c48;

typedef struct F3aSub_09044_5c48 {
    u8 pad00[0x18];
    u8 b18;
    u8 pad19[5];
    u8 b1E;
    u8 pad1F[0x11];
    u8 m30[0x60];
    u8 m90[0x18];
    u16 selectedVertex;
    u16 selectedEntry;
} F3aSub_09044_5c48;

typedef struct F3aCtx_09044_5c48 {
    u8 pad00[4];
    u8 m04[0x7C];
    F3aMat_09044_5c48 m80;
    F3aMat_09044_5c48 mC0;
    F3aWork_09044_5c48 work;
    u8 pad150[0xC2];
    s16 h212;
    u8 pad214[6];
    s16 h21A;
    u8 pad21C[2];
    s8 b21E;
    u8 pad21F;
    F3aSub_09044_5c48 *sub;
    u8 pad224[0x9C];
    F3aMat_09044_5c48 m2C0;
    u8 m300[0x60];
    void *ptrs[1];
} F3aCtx_09044_5c48;

void *opus_no_get(void *a0, void *a1, s32 a2);
MdcHdr *opps_mdc_init(void *a0, void *a1, void *a2, void *a3, s32 a4);
void opps_mdc_point4_init(void *a0, void *a1, void *a2, void *a3, void *a4);
void *opus_local_get(void *a0, void *a1);
void opus_rt_m_chara(void *dst, u32 a1, float f0, void *a2, void *a3, s32 a4);
s32 opus_md_draw_band_fog(void *mesh, F3aWork_09044_5c48 *work, F3aSub_09044_5c48 *sub, void *object, F3aMat_09044_5c48 *matrix);
struct T6_Blk;
struct T6_BlkPool;
struct T6_Blk *opus_osu_set(struct T6_BlkPool *p, void *arg, void *w, int key);
void op_apply_m_w1(void *dst, void *a, void *b);
void op_xyz_scale(void *dst, void *src, float f0);

u8 *opus_cmd_md_band_spawn(F3aCtx_09044_5c48 *ctx, u8 *cmd)
{
    u8 pad[0x20];
    F3aMat_09044_5c48 m0;
    F3aMat_09044_5c48 m1;
    F3aMat_09044_5c48 m2;
    F3aMat_09044_5c48 m3;
    F3aMat_09044_5c48 m4;
    F3aSub_09044_5c48 *sub = ctx->sub;
    u8 *p300 = ctx->m300;
    void *p0 = ctx->ptrs[sub->b1E];
    u8 *obj;
    MdcHdr *list;
    MdcModelEntry *ent;

    switch (ctx->h21A & 0xF000) {
    case 0x1000: {
        F3aWork_09044_5c48 *work = &ctx->work;
        F3aMat_09044_5c48 *pC0;
        F3aMat_09044_5c48 *p80;
        s32 i;
        u8 *sub90 = sub->m90;
        void *tmp;

        obj = (u8 *)opus_no_get(p300, sub, *(s16 *)(cmd + 2));
        list = opps_mdc_init(work, ctx, p300, sub, *(s16 *)(cmd + 4));
        opps_mdc_point4_init(work, ctx, p300, sub, cmd + 4);
        pC0 = &ctx->mC0;
        p80 = &ctx->m80;
        work->b4D = 0;
        *(volatile u8 *)&work->b4C = 0x80;
        *(volatile u_long64 *)&work->u10 = 0;
        work->u18 = *(volatile u32 *)(obj + 0xC8); /* DEBT(FAKE): volatile read steers load/store order */
        *(volatile u32 *)&work->u1C = 0;
        *(volatile u16 *)&sub->selectedVertex = 0;
        *(volatile u16 *)&sub->selectedEntry = 0;
        tmp = opus_local_get(ctx, sub);
        op_mul_m(&m1, &ctx->m2C0, tmp);
        opus_rt_m_chara(&m2, sub->b18, 256.0f, sub->m30, sub90, ctx->b21E);
        MMI_SQ_ZERO(0, ctx);
        opus_rt_m_chara(&m3, sub->b18, 256.0f, ctx->m04, sub90, ctx->b21E);
        opus_rt_m_chara(p80, sub->b18, 256.0f, 0, sub90, ctx->b21E);
        work->p2C = &m4;
        ent = list->entries;
        for (i = 0; i < list->count; i++, ent++) {
            u16 vertexIndex;
            op_mul_m(&m0, &m2, ent->mat);
            op_mul_m(pC0, &m1, &m0);
            op_mul_m(&m0, p80, ent->mat);
            op_mul_m(&m4, &m3, ent->mat);
            vertexIndex = (u16)opus_md_draw_band_fog(ent->pkt, work, sub, obj, &m4);
            if (vertexIndex != 0) {
                sub->selectedVertex = vertexIndex;
                sub->selectedEntry = i;
            }
        }
        cmd += 14;
        break;
    }
    case 0x2000:
        if (ctx->h212 != 0) {
            return cmd + 6;
        }
        if (sub->selectedVertex != 0) {
            obj = (void *)opus_osu_set((struct T6_BlkPool *)p300, sub, cmd + *(s16 *)(cmd + 2), 1);
            if (obj != 0) {
                u32 idx;
                u8 *data;
                u8 *vert;

                list = op_oef2_a_get(p0, 4, *(s16 *)(cmd + 4));
                idx = sub->selectedEntry;
                ent = list->entries;
                ent += idx;
                data = opus_hd_ptr_get(list, idx);
                vert = data + *(u32 *)(data + 8) + (sub->selectedVertex << 4);

                opus_rt_m_chara(ctx, sub->b18, 256.0f, sub->m30, sub->m90, ctx->b21E);
                op_mul_m(ctx, ctx, ent->mat);
                op_apply_m_w1(obj + 0x90, ctx, vert);
                op_xyz_scale(obj + 0x40, obj + 0x90, 16.0f);
                *(u32 *)(obj + 0x4C) = 0;
            }
        }
        cmd += 6;
        break;
    }
    return cmd;
}
