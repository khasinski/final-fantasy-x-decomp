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

ScriptSub *opus_no_get(void *pool, ScriptSub *sub, s32 id);
MdcHdr *opps_mdc_init(ReflectionDraw *req, ScriptThread *thread, void *pool, ScriptSub *sub, s32 index);
void opps_mdc_point4_init(ReflectionDraw *req, ScriptThread *thread, void *pool, ScriptSub *sub, s16 *args);
void *opus_local_get(ScriptThread *thread, ScriptSub *sub);
void op_mul_m(void *dst, void *a, void *b);
void opus_rt_m_chara(void *dst, u32 id, float scale, float *angles, float *position, s32 inBattle);
void op_oef2_tex0_get_thunk(void *res, s16 id, void *out);
void opus_md_draw_ref_fog(void *omd, ReflectionDraw *req, ScriptSub *sub, ScriptSub *unusedNode, void *envTex);
int op1_mdc_ref_nolight(MdcHdr *mdc, ReflectionDraw *req, void *rootMatrix, void *cameraMatrix, void *screenMatrix, void *envTex,
                       float scale, void *envRootMatrix);

s16 *opus_cmd_md_ref(ScriptThread *ctx, s16 *cmd)
{
    u8 envTex[0x20];
    float partMatrix[4][4];
    float viewMatrix[4][4];
    float rootMatrix[4][4];
    OpusPool *pool = &ctx->pool;
    ScriptSub *sub = ctx->sub;
    float scale = 256.0f;
    void *drawMatrix;
    void *envRootMatrix;
    MdcHdr *res;
    void *archive;
    ScriptSub *node;
    u16 flags;
    ReflectionDraw *req;
    s32 alpha;

    archive = pool->resources[sub->resourceIndex].effect;
    node = opus_no_get(pool, sub, cmd[1]);
    flags = ctx->flags;
    if (flags & 0x800) {
        scale = node->params[0].w;
    }

    switch (flags & 0xF000) {
    case 0x1000: {
        float *position = &sub->pos[0];
        MdcModelEntry *ent;
        void *block = ctx->scratch.bytes;

        req = block;
        res = opps_mdc_init(req, ctx, pool, sub, cmd[3]);
        opps_mdc_point4_init(req, ctx, pool, sub, &cmd[3]);
        envRootMatrix = ctx->modelMatrix;
        {
            void *tmp = opus_local_get(ctx, sub);
            ent = res->entries;
            op_mul_m(viewMatrix, ctx->screenMatrix, tmp);
        }
        drawMatrix = ctx->drawMatrix;
        req->u = (s32)node->pos[0] << 16;
        req->v = (s32)node->pos[1] << 16;
        alpha = (s32)node->params[1].w;
        if (alpha >= 255) {
            alpha = 255;
        }
        if (alpha < 0) {
            alpha = 0;
        }
        req->color = node->data.draw.color.word;
        ((u8 *)&req->color)[3] = alpha;
        opus_rt_m_chara(rootMatrix, sub->characterId, scale, sub->params[0].xyz, position, ctx->inBattle);
        opus_rt_m_chara(envRootMatrix, sub->characterId, scale, node->params[0].xyz, position, ctx->inBattle);
        op_oef2_tex0_get_thunk(archive, cmd[2], envTex);
        req->localMatrix = partMatrix;
        alpha = res->count;
        while (alpha > 0) {
            alpha--;
            op_mul_m(partMatrix, rootMatrix, ent->mat);
            op_mul_m(drawMatrix, viewMatrix, partMatrix);
            op_mul_m(partMatrix, envRootMatrix, ent->mat);
            opus_md_draw_ref_fog(ent->pkt, req, sub, node, envTex);
            ent++;
        }
        cmd += 8;
        break;
    }
    case 0x2000: {
        float *position = &sub->pos[0];
        void *block = ctx->scratch.bytes;

        req = block;
        res = opps_mdc_init(req, ctx, pool, sub, cmd[3]);
        envRootMatrix = ctx->modelMatrix;
        {
            void *tmp = opus_local_get(ctx, sub);
            op_mul_m(viewMatrix, ctx->screenMatrix, tmp);
        }
        req->u = (s32)node->pos[0] << 16;
        req->v = (s32)node->pos[1] << 16;
        req->color = node->data.draw.color.word;
        req->specular = sub->data.draw.color.word;
        alpha = (s32)node->params[1].w;
        if (alpha >= 255) {
            alpha = 255;
        }
        if (alpha < 0) {
            alpha = 0;
        }
        ((u8 *)&req->color)[3] = alpha;
        opus_rt_m_chara(rootMatrix, sub->characterId, scale, sub->params[0].xyz, position, ctx->inBattle);
        opus_rt_m_chara(envRootMatrix, sub->characterId, scale, node->params[0].xyz, position, ctx->inBattle);
        op_oef2_tex0_get_thunk(archive, cmd[2], envTex);
        cmd += 4;
        op1_mdc_ref_nolight(res, req, rootMatrix, 0, 0, envTex, sub->params[0].w * 16.0f, envRootMatrix);
        break;
    }
    }
    return cmd;
}
