#include "common.h"
#include "ffx/mdc_model.h"
#include "ffx/types.h"

/* The flat UV and color words preserve the original store scheduling.
 * OpMdDrawReq.uv.offset and .color.channel change alias analysis here. */
typedef struct ReflectionDraw {
    u8 pad00[0x10];
    s32 u;
    s32 v;
    u32 color;
    u32 specular;
    u8 pad20[0xC];
    void *localMatrix;
} ReflectionDraw;

#if defined(__R5900__)
typedef char RefDrawLayout[
    sizeof(ReflectionDraw) == 0x30 &&
    offsetof(ReflectionDraw, u) == offsetof(OpMdDrawReq, uv.offset.u) &&
    offsetof(ReflectionDraw, v) == offsetof(OpMdDrawReq, uv.offset.v) &&
    offsetof(ReflectionDraw, color) == offsetof(OpMdDrawReq, color) &&
    offsetof(ReflectionDraw, specular) == offsetof(OpMdDrawReq, specular) &&
    offsetof(ReflectionDraw, localMatrix) == offsetof(OpMdDrawReq, localMatrix) ? 1 : -1];
#endif

ScriptSub *opus_no_get(void *a0, ScriptSub *a1, s32 a2);
MdcHdr *opps_mdc_init(ReflectionDraw *a0, ScriptThread *a1, void *a2, ScriptSub *a3, s32 a4);
void opps_mdc_point4_init(ReflectionDraw *a0, ScriptThread *a1, void *a2, ScriptSub *a3, s16 *a4);
void *opus_local_get(ScriptThread *a0, ScriptSub *a1);
void op_mul_m(void *dst, void *a1, void *a2);
void opus_rt_m_chara(void *dst, u32 a1, float f0, float *a2, float *a3, s32 t0);
void op_oef2_tex0_get_thunk(void *res, s16 id, void *out);
void opus_md_draw_ref_fog(void *a0, ReflectionDraw *a1, ScriptSub *a2, ScriptSub *a3, void *t0);
int op1_mdc_ref_nolight(MdcHdr *mdc, ReflectionDraw *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);

s16 *opus_cmd_md_ref(ScriptThread *ctx, s16 *cmd)
{
    u8 sp00[0x20];
    float mtx20[4][4];
    float mtx60[4][4];
    float mtxA0[4][4];
    OpusPool *s1 = &ctx->pool;
    ScriptSub *s5 = ctx->sub;
    float f20 = 256.0f;
    void *mtxC0;
    void *mtx80;
    MdcHdr *res;
    void *p236;
    ScriptSub *s6;
    u16 flags;
    ReflectionDraw *s4;
    s32 alpha;

    p236 = s1->resources[s5->resourceIndex].effect;
    s6 = opus_no_get(s1, s5, cmd[1]);
    flags = ctx->flags;
    if (flags & 0x800) {
        f20 = s6->params[0].w;
    }

    switch (flags & 0xF000) {
    case 0x1000: {
        float *s0 = &s5->pos[0];
        MdcModelEntry *ent;
        void *block = ctx->scratch.bytes;

        s4 = block;
        res = opps_mdc_init(s4, ctx, s1, s5, cmd[3]);
        opps_mdc_point4_init(s4, ctx, s1, s5, &cmd[3]);
        mtx80 = ctx->modelMatrix;
        {
            void *tmp = opus_local_get(ctx, s5);
            ent = res->entries;
            op_mul_m(mtx60, ctx->screenMatrix, tmp);
        }
        mtxC0 = ctx->drawMatrix;
        s4->u = (s32)s6->pos[0] << 16;
        s4->v = (s32)s6->pos[1] << 16;
        alpha = (s32)s6->params[1].w;
        if (alpha >= 255) {
            alpha = 255;
        }
        if (alpha < 0) {
            alpha = 0;
        }
        s4->color = s6->data.draw.color.word;
        ((u8 *)&s4->color)[3] = alpha;
        opus_rt_m_chara(mtxA0, s5->characterId, f20, s5->params[0].xyz, s0, ctx->inBattle);
        opus_rt_m_chara(mtx80, s5->characterId, f20, s6->params[0].xyz, s0, ctx->inBattle);
        op_oef2_tex0_get_thunk(p236, cmd[2], sp00);
        s4->localMatrix = mtx20;
        alpha = res->count;
        while (alpha > 0) {
            alpha--;
            op_mul_m(mtx20, mtxA0, ent->mat);
            op_mul_m(mtxC0, mtx60, mtx20);
            op_mul_m(mtx20, mtx80, ent->mat);
            opus_md_draw_ref_fog(ent->pkt, s4, s5, s6, sp00);
            ent++;
        }
        cmd += 8;
        break;
    }
    case 0x2000: {
        float *s1p = &s5->pos[0];
        void *block = ctx->scratch.bytes;

        s4 = block;
        res = opps_mdc_init(s4, ctx, s1, s5, cmd[3]);
        mtx80 = ctx->modelMatrix;
        {
            void *tmp = opus_local_get(ctx, s5);
            op_mul_m(mtx60, ctx->screenMatrix, tmp);
        }
        s4->u = (s32)s6->pos[0] << 16;
        s4->v = (s32)s6->pos[1] << 16;
        s4->color = s6->data.draw.color.word;
        s4->specular = s5->data.draw.color.word;
        alpha = (s32)s6->params[1].w;
        if (alpha >= 255) {
            alpha = 255;
        }
        if (alpha < 0) {
            alpha = 0;
        }
        ((u8 *)&s4->color)[3] = alpha;
        opus_rt_m_chara(mtxA0, s5->characterId, f20, s5->params[0].xyz, s1p, ctx->inBattle);
        opus_rt_m_chara(mtx80, s5->characterId, f20, s6->params[0].xyz, s1p, ctx->inBattle);
        op_oef2_tex0_get_thunk(p236, cmd[2], sp00);
        cmd += 4;
        op1_mdc_ref_nolight(res, s4, mtxA0, 0, 0, sp00, s5->params[0].w * 16.0f, mtx80);
        break;
    }
    }
    return cmd;
}
