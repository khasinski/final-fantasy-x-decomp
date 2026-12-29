#include "common.h"
#include "ffx/mdc_model.h"
#include "ffx/types.h"

#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"

ScriptSub *opus_no_get(void *pool, void *sub, s16 id);
MdcHdr *opps_mdc_init(void *req, void *thread, void *pool, void *sub, s32 index);
void opps_mdc_point4_init(void *req, void *thread, void *pool, void *sub, void *args);
void *opus_local_get(void *thread, void *sub);
void opus_rt_m_chara(void *thread, s32 chr, float scale, void *angles, void *position, s32 inBattle);
s32 opus_md_draw_band_nofog(void *packet, void *req, void *sub, void *obj);
struct T6_BlkPool;
ScriptSub *opus_osu_set(struct T6_BlkPool *p, void *arg, void *w, int key);
void op_apply_m_w1(void *dst, void *a, void *b);
void op_xyz_scale(void *dst, void *src, float f0);

u8 *opus_cmd_md_band_spawn_nofog(ScriptThread *ctx, u8 *cmd)
{
    u8 pad[0x20];
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    ScriptSub *sub = ctx->sub;
    OpusPool *p300 = &ctx->pool;
    void *p0 = ctx->pool.resources[sub->resourceIndex].effect;
    ScriptSub *obj;
    MdcHdr *list;
    MdcModelEntry *ent;

    switch ((s16)ctx->flags & 0xF000) {
    case 0x1000: {
        OpMdDrawReq *work = &ctx->scratch.draw;
        float (*pC0)[4];
        float (*p80)[4];
        s32 i;
        float *sub90 = sub->pos;
        void *tmp;

        obj = opus_no_get(p300, sub, *(s16 *)(cmd + 2));
        list = opps_mdc_init(work, ctx, p300, sub, *(s16 *)(cmd + 4));
        opps_mdc_point4_init(work, ctx, p300, sub, cmd + 4);
        pC0 = ctx->drawMatrix;
        p80 = ctx->modelMatrix;
        work->lightLevel = 0;
        work->baseLevel = 0x80;
        work->uv.packed = 0;
        {
            u32 color = obj->data.shadow.color;
            work->specular = 0;
            sub->scratch.operands[0] = 0;
            sub->scratch.operands[1] = 0;
            work->color.packed = color;
        }
        tmp = opus_local_get(ctx, sub);
        op_mul_m(m1, ctx->screenMatrix, tmp);
        opus_rt_m_chara(m2, sub->characterId, 256.0f, sub->params, sub90, ctx->inBattle);
        opus_rt_m_chara(p80, sub->characterId, 256.0f, 0, sub90, ctx->inBattle);
        work->localMatrix = m0;
        ent = list->entries;
        for (i = 0; i < list->count; i++, ent++) {
            u16 ret;
            op_mul_m(m0, m2, ent->mat);
            op_mul_m(pC0, m1, m0);
            op_mul_m(m0, p80, ent->mat);
            ret = (u16)opus_md_draw_band_nofog(ent->pkt, work, sub, obj);
            if (ret != 0) {
                sub->scratch.operands[0] = ret;
                sub->scratch.operands[1] = i;
            }
        }
        cmd += 14;
        break;
    }
    case 0x2000:
        if (ctx->updatesPaused != 0) {
            return cmd + 6;
        }
        if (sub->scratch.operands[0] != 0) {
            obj = opus_osu_set((struct T6_BlkPool *)p300, sub, cmd + *(s16 *)(cmd + 2), 1);
            if (obj != 0) {
                u32 idx;
                u8 *data;
                u8 *vert;

                list = op_oef2_a_get(p0, OEF2_TABLE_MODELS, *(s16 *)(cmd + 4));
                idx = sub->scratch.operands[1];
                ent = list->entries;
                ent += idx;
                data = opus_hd_ptr_get(list, idx);
                vert = data + *(u32 *)(data + 8) + (sub->scratch.operands[0] << 4);

                opus_rt_m_chara(ctx, sub->characterId, 256.0f, sub->params, sub->pos, ctx->inBattle);
                op_mul_m(ctx, ctx, ent->mat);
                op_apply_m_w1(obj->pos, ctx, vert);
                op_xyz_scale(&obj->params[1], obj->pos, 16.0f);
                *(u32 *)&obj->params[1].w = 0;
            }
        }
        cmd += 6;
        break;
    }
    return cmd;
}
