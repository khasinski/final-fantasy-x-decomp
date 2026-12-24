#include "common.h"
#include "ffx/model_draw.h"
#include "ffx/oef2.h"
#include "vu0.h"

ScriptSub *opus_no_get(OpusPool *, ScriptSub *, s16);
void *opus_local_get(ScriptThread *, ScriptSub *);
void opus_rt_m_chara(void *, u32, float, void *, void *, s32);
void op_mul_m(void *, void *, void *);
void opus_md_list_bounds(MdcHdr *, void *, float *, float *);
void opus_md_draw_y_fade(void *, OpMdDrawReq *, ScriptSub *, ScriptSub *, float *);

s16 *opus_cmd_md_y_fade(ScriptThread *th, s16 *pc)
{
    float m00[4][4];
    Vec4 m40[4];
    Vec4 m80[4];
    OpusPool *pool;
    ScriptSub *sub;
    Oef2Hdr *res;
    MdcHdr *model;
    ScriptSub *other;
    OpMdDrawReq *ctx;
    MdcModelEntry *part;
    void *m80_p;
    void *m40_p;
    void *mC0_p;
    float *min;
    int i;
    s16 op;

    sub = th->sub;
    pool = &th->pool;
    res = pool->resources[sub->resourceIndex].effect;

    op = th->flags;
    switch (op & 0xF000) {
    case 0x0000:
        m80_p = th->modelMatrix;
        model = op_oef2_a_get(res, OEF2_TABLE_MODELS, pc[1]);
        min = sub->data.localMatrix[1];
        pc += 2;
        opus_rt_m_chara(m80_p, sub->characterId, 256.0f, th, sub->pos, th->inBattle);
        opus_md_list_bounds(model, m80_p, min, sub->data.localMatrix[2]);
        break;
    case 0x1000:
        m80_p = th->modelMatrix;
        m40_p = th->workMatrix.values;
        mC0_p = th->drawMatrix;
        MMI_SQ_ZERO(0, th);
        th->result.values[0][1] = sub->params[0].xyz[1];
        ctx = &th->scratch.draw;
        opus_rt_m_chara(m80_p, sub->characterId, 256.0f, th, sub->pos, th->inBattle);
        min = sub->data.localMatrix[1];
        model = opps_mdc_init(ctx, th, pool, sub, pc[2]);
        ctx->localMatrix = m00;
        ctx->lightPositions = m40;
        ctx->lightColors = m80;
        opps_mdc_point4_init(ctx, th, pool, sub, pc + 2);
        part = model->entries;
        {
            void *local = opus_local_get(th, sub);
            op_mul_m(m40_p, th->screenMatrix, local);
        }
        other = opus_no_get(pool, sub, pc[1]);
        for (i = model->count; i > 0; i--, part++) {
            op_mul_m(m00, m80_p, part->mat);
            op_mul_m(mC0_p, m40_p, m00);
            opus_md_draw_y_fade(part->pkt, ctx, sub, other, min);
        }
        pc += 7;
        break;
    }
    return pc;
}
