#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/model_draw.h"
#include "model_draw_vu0.h"

extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern s32 op_ffxambient_to_omdambient(void);
extern void op_md_vertex_point4_plus_ffx_fog(void *omd, void *req, void *spr);
extern void HEIGHT_FADE_DRAW_SUBFUNC(void *omd, void *req, void *spr);

extern u32 g_OpTexSizeTable[];
extern P1MdEnv g_OpMdGsEnvPacket[];

void HEIGHT_FADE_DRAW_FUNC(P1MdOmd *omd, u8 *req_in, void *unusedSub, ScriptSub *sub, P1MdBounds *bounds)
{
    u8 stack_pad[0xA0];
    P1MdSpr *spr;
    P1MdReq *req;
    void *nrm_buf;
    P1MdPrim *prim;
    s32 count;
    void *vtx_buf;
    s32 fog;
    P1MdEnv *env;

    (void)unusedSub;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a1 and before sd s6..s4 */

    spr = op_spr_alloc(0x1800);
    req = &spr->req;
    P1_MD_COPY_QW(req, req_in);
    P1_MD_COPY_QW((u8 *)spr + 0x310, req_in + 0x10);
    P1_MD_COPY_QW((u8 *)spr + 0x320, req_in + 0x20);
    P1_MD_COPY_QW((u8 *)spr + 0x330, req_in + 0x30);
    req_in += 0x40;
    P1_MD_COPY_QW((u8 *)spr + 0x340, req_in);
    P1_MD_ZERO_QW(0x1E0, spr);

    {
        float center = bounds->max[1];
        float halfHeight = center - bounds->min[1];
        float depth = halfHeight * sub->params[1].xyz[1];
        float fraction = 0.05f;
        float unit = 1.0f / 256.0f;
        req->vtx_src = (u8 *)omd + omd->vtx_off;
        req->nrm_src = (u8 *)omd + omd->nrm_off;
        halfHeight *= fraction;
        depth *= unit;
        P1_MD_HEIGHT_FADE(spr)->halfHeight = halfHeight;
        P1_MD_HEIGHT_FADE(spr)->slope = halfHeight;
        center -= depth;
        P1_MD_HEIGHT_FADE(spr)->center = center;
        P1_MD_HEIGHT_FADE(spr)->lower = center - halfHeight;
        P1_MD_HEIGHT_FADE(spr)->upper = center + halfHeight;
    }

    P1_MD_STORE_COLOR(req->color, spr);
    fog = op_ffxambient_to_omdambient();
    P1_MD_INIT_FOG_SPECULAR(spr->req.ambient, req->fog_alpha, fog, spr);
    {
        u8 *base = req->vtx_base;
        u8 *nrm = base + (omd->vtx_cnt << HEIGHT_FADE_DRAW_VTX_SHIFT);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
    }
    op_md_vertex_point4_plus_ffx_fog(omd, req, spr);
    HEIGHT_FADE_DRAW_SUBFUNC(omd, req, spr);

    env = g_OpMdGsEnvPacket;
    spr->dma_tag = 0x70000005UL;
    spr->dma_pad = 0UL;
    spr->state_tag = 0x4000000000008001UL;
    spr->state_regs = 0xEEEEEEEEUL;
    spr->tex0_reg = GS_REG_TEX0_1;

    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    if (req->alpha.half != 0) {
        spr->alpha_lo = req->alpha.b.lo;
        spr->alpha_hi = req->alpha.b.hi;
    } else {
        spr->alpha_lo = omd->alpha_lo;
        spr->alpha_hi = omd->alpha_hi;
    }
    spr->alpha_reg = 0x42UL;
    spr->envEntry = env->entries[3];
    spr->clamp_val = 5UL;
    spr->clamp_reg = 8UL;

    P1_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
next_prim:
    switch (prim->type) {
    case MDC_TRIANGLE_GROUP:
#ifdef HEIGHT_FADE_DRAW_UNPACK_PRIM_COLOR
        spr->tag0 = 0x903DC00000008001UL;
        spr->tag1 = 0x9035C00000008001UL;
        spr->reglist0 = 0x0000000412412412UL;
        spr->reglist1 = 0x0000000412412412UL;
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
        spr->tex0_lo = prim->tex0_lo + req->tex_off_lo;
        spr->tex0_hi = prim->tex0_hi + (req->tex_off_hi << 5);
#else
        spr->tag0 = 0x902DC00000008001UL;
        spr->tag1 = 0x9025C00000008001UL;
        spr->reglist0 = 0x0000000412412412UL;
        spr->reglist1 = 0x0000000412412412UL;
        spr->tex0_lo = prim->tex0_lo + req->tex_off_lo;
        spr->tex0_hi = prim->tex0_hi + (req->tex_off_hi << 5);
#endif
        P1_MD_UV_SCROLL_AND_KICK_STATE(spr, g_OpTexSizeTable, req->uv_u, req->uv_v);
        count = prim->tri_cnt;
        g_OpDrawStats.submittedTriangles += count;
        prim++;
#ifdef HEIGHT_FADE_DRAW_UNPACK_PRIM_COLOR
        P1_MD_DRAW_TRIS_WEIGHT_FADE(prim, count, vtx_buf, nrm_buf, spr);
#else
        P1_MD_DRAW_TRIS_WEIGHT_FADE_VTX16(prim, count, vtx_buf, nrm_buf, spr);
#endif
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    default:
        break;
    }
    dmaWaitGif();
    op_spr_free(0x1800);
    (void)stack_pad;
}
