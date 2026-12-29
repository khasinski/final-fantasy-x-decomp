#include "common.h"
#include "ffx/model_draw.h"
#include "ffx/oef2.h"
#include "shared/draw/dissolve/triangle_fade_pool.h"
#include "vu0.h"

ScriptSub *opus_no_get(OpusPool *, ScriptSub *, s16);
void *opus_local_get(ScriptThread *, ScriptSub *);
void opus_rt_m_chara(void *, u32, float, void *, void *, s32);
void op_mul_m(void *, void *, void *);
void *op_malloc(void *, int);
void op_xyz_scale(float *, float *, float);

void opus_dissolve_sparks_init(void *, int);
void opus_dissolve_sparks_emit(void *, float *, float *);
void opus_dissolve_sparks_draw(void *, ScriptThread *);
u32 opus_tri_fade_pool_size(void *, int);
void opus_tri_fade_pool_init(P3FadePool *, void *, void *, int);
void opus_tri_fade_pool_collect(MdcHdr *, P3FadePool *, void *, void *, float (*)[4], float);
void opus_tri_fade_pool_update(P3FadePool *);
int opus_md_draw_tri_dissolve_fog(void *, OpMdDrawReq *, ScriptSub *, ScriptSub *, P3FadePool *, int);

s16 *opus_cmd_tri_dissolve(ScriptThread *th, s16 *pc)
{
    Vec4 m00[4];
    Vec4 m40[4];
    float m80[4][4];
    int flag;
    OpusPool *pool;
    ScriptSub *sub;
    Oef2Hdr *res;
    int n;
    MdcHdr *model;
    P3FadePool *work;
    void *other_work;
    ScriptSub *other;
    OpMdDrawReq *ctx;
    MdcModelEntry *part;
    void *m80_p;
    void *mC0_p;
    void *m40_p;
    int i;
    s16 op;
    float f;

    sub = th->sub;
    pool = &th->pool;
    res = pool->resources[sub->resourceIndex].effect;

    op = th->flags;
    switch (op & 0xF000) {
    case 0x0000:
        n = pc[1];
        pc += 2;
        opus_dissolve_sparks_init(sub->work.ptr = op_malloc(th->pool.heap, n * 32 + 16), n);
        break;
    case 0x1000:
        op_xyz_scale(th->result.values[0], sub->params[0].xyz, 1.0f / 256);
        pc += 1;
        opus_dissolve_sparks_emit(sub->work.ptr, sub->pos, th->result.values[0]);
        break;
    case 0x2000:
        {
            void *local = opus_local_get(th, sub);
            pc += 1;
            op_mul_m(th, th->screenMatrix, local);
        }
        opus_dissolve_sparks_draw(sub->work.ptr, th);
        break;
    case 0x4000:
        m80_p = th->modelMatrix;
        model = op_oef2_a_get(res, OEF2_TABLE_MODELS, pc[1]);
        n = pc[2];
        work = sub->work.ptr = op_malloc(th->pool.heap, opus_tri_fade_pool_size(model, n));
        MMI_SQ_ZERO(0, th);
        pc += 3;
        opus_rt_m_chara(m80_p, sub->characterId, 256.0f, th, sub->pos, th->inBattle);
        opus_tri_fade_pool_init(work, model, m80_p, n);
        break;
    case 0x5000:
        work = sub->work.ptr;
        other_work = opus_no_get(pool, sub, pc[3])->work.ptr;
        m80_p = th->modelMatrix;
        other = opus_no_get(pool, sub, pc[1]);
        MMI_SQ_ZERO(0, th);
        th->result.values[0][1] = sub->params[0].xyz[1];
        opus_rt_m_chara(m80_p, sub->characterId, 256.0f, th, sub->pos, th->inBattle);
        f = work->max[1] - (work->max[1] - work->min[1]) * other->params[1].xyz[1] * (1.0f / 256);
        model = op_oef2_a_get(res, OEF2_TABLE_MODELS, pc[2]);
        pc += 4;
        opus_tri_fade_pool_collect(model, work, other_work, m80_p, (void *)0x01F80000, f);
        opus_tri_fade_pool_update(work);
        break;
    case 0x6000:
        m80_p = th->modelMatrix;
        m40_p = th->workMatrix.values;
        mC0_p = th->drawMatrix;
        MMI_SQ_ZERO(0, th);
        th->result.values[0][1] = sub->params[0].xyz[1];
        flag = 0;
        ctx = &th->scratch.draw;
        opus_rt_m_chara(m80_p, sub->characterId, 256.0f, th, sub->pos, th->inBattle);
        model = opps_mdc_init(ctx, th, pool, sub, pc[2]);
        ctx->localMatrix = m80;
        ctx->lightColors = m40;
        ctx->lightPositions = m00;
        opps_mdc_point4_init(ctx, th, pool, sub, pc + 2);
        part = model->entries;
        {
            void *local = opus_local_get(th, sub);
            op_mul_m(m40_p, th->screenMatrix, local);
        }
        other = opus_no_get(pool, sub, pc[1]);
        work = sub->work.ptr;
        for (i = model->count; i > 0; i--, part++) {
            op_mul_m(m80, m80_p, part->mat);
            op_mul_m(mC0_p, m40_p, m80);
            flag = opus_md_draw_tri_dissolve_fog(part->pkt, ctx, sub, other, work, flag);
        }
        pc += 7;
        break;
    }
    return pc;
}
