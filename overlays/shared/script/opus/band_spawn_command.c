#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"

ScriptSub *opus_no_get(OpusPool *, ScriptSub *, s16);
ScriptSub *opus_osu_set(OpusPool *, ScriptSub *, u16 *, int);
void *opus_local_get(ScriptThread *, ScriptSub *);
void opus_rt_m_chara(void *, u32, float, void *, void *, s32);
s32 opus_md_draw_band_fog(void *, OpMdDrawReq *, ScriptSub *, ScriptSub *, void *);
void op_apply_m_w1(void *, void *, void *);
void op_xyz_scale(float *, float *, float);

u8 *opus_cmd_md_band_spawn(ScriptThread *ctx, u8 *cmd)
{
    u8 pad[0x20];
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float m3[4][4];
    float m4[4][4];
    ScriptSub *sub = ctx->sub;
    OpusPool *pool = &ctx->pool;
    struct Oef2Hdr *resource = pool->resources[sub->resourceIndex].effect;
    ScriptSub *obj;
    MdcHdr *list;
    MdcModelEntry *ent;

    switch ((s16)ctx->flags & 0xF000) {
    case 0x1000: {
        OpMdDrawReq *work = &ctx->scratch.draw;
        float (*pC0)[4];
        float (*p80)[4];
        s32 i;
        float *position = sub->pos;
        void *tmp;
        u32 color;

        obj = opus_no_get(pool, sub, *(s16 *)(cmd + 2));
        list = opps_mdc_init(work, ctx, pool, sub, *(s16 *)(cmd + 4));
        opps_mdc_point4_init(work, ctx, pool, sub, (s16 *)(cmd + 4));
        pC0 = ctx->drawMatrix;
        p80 = ctx->modelMatrix;
        work->lightLevel = 0;
        work->baseLevel = 0x80;
        work->uv.packed = 0;
        color = obj->data.draw.color.word;
        work->specular = 0;
        sub->scratch.operands[0] = 0;
        sub->scratch.operands[1] = 0;
        work->color.packed = color;
        tmp = opus_local_get(ctx, sub);
        op_mul_m(m1, ctx->screenMatrix, tmp);
        opus_rt_m_chara(m2, sub->characterId, 256.0f, sub->params, position, ctx->inBattle);
        MMI_SQ_ZERO(0, ctx);
        opus_rt_m_chara(m3, sub->characterId, 256.0f, &ctx->result.values[0][1], position, ctx->inBattle);
        opus_rt_m_chara(p80, sub->characterId, 256.0f, 0, position, ctx->inBattle);
        work->localMatrix = m4;
        ent = list->entries;
        for (i = 0; i < list->count; i++, ent++) {
            u16 vertexIndex;
            op_mul_m(m0, m2, ent->mat);
            op_mul_m(pC0, m1, m0);
            op_mul_m(m0, p80, ent->mat);
            op_mul_m(m4, m3, ent->mat);
            vertexIndex = (u16)opus_md_draw_band_fog(ent->pkt, work, sub, obj, m4);
            if (vertexIndex != 0) {
                sub->scratch.operands[0] = vertexIndex;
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
            obj = opus_osu_set(pool, sub, (u16 *)(cmd + *(s16 *)(cmd + 2)), 1);
            if (obj != 0) {
                u32 idx;
                u8 *data;
                u8 *vert;

                list = op_oef2_a_get(resource, OEF2_TABLE_MODELS, *(s16 *)(cmd + 4));
                idx = sub->scratch.operands[1];
                ent = list->entries;
                ent += idx;
                data = opus_hd_ptr_get(list, idx);
                vert = data + *(u32 *)(data + 8) + (sub->scratch.operands[0] << 4);

                opus_rt_m_chara(ctx, sub->characterId, 256.0f, sub->params, sub->pos, ctx->inBattle);
                op_mul_m(ctx, ctx, ent->mat);
                op_apply_m_w1(obj->pos, ctx, vert);
                op_xyz_scale(obj->params[1].xyz, obj->pos, 16.0f);
                obj->params[1].w = 0.0f;
            }
        }
        cmd += 6;
        break;
    }
    return cmd;
}
