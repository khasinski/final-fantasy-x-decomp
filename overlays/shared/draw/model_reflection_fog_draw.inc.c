#include "common.h"
#include "ffx/model_draw.h"
#include "model_draw_vu0.h"

extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern void *op_md_spr_init(void *omd, void *req, void *spr);
extern s32 op_ffxambient_to_omdambient(void);
extern void op_md_vertex_point4_plus_ffx_fog(void *omd, void *req, void *spr);
extern void op_md_ref_uv_make(void *omd, void *req, void *spr, void *uv_buf, s32 a4, s32 a5, s32 a6);

extern u32 g_OpTexSizeTable[];

void REFLECTION_FOG_DRAW_FUNC(P1MdOmd *omd, P1MdReq *req, ScriptSub *sub, void *unusedNode, P1MdEnvTexture *envTex)
{
    s32 count;
    P1MdSprTex *spr;
    register void *nrm_buf __asm__("$22"); /* DEBT(REG): keep nrm_buf in $s6 across prim loop */
    P1MdPrim *prim;
    void *vtx_buf;
    s32 fog;

    (void)unusedNode;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s8..s2 */

    spr = op_spr_alloc(0x1800);
    omd->flags |= 4;
    req = op_md_spr_init(omd, req, spr);
    P1_MD_STORE_COLOR(req->color, spr);
    fog = op_ffxambient_to_omdambient();
    P1_MD_INIT_FOG_SPECULAR(req->ambient, req->fog_alpha, fog, spr);
#ifdef REFLECTION_FOG_DRAW_INIT_BUFS
    {
        u8 *base = req->vtx_base;
        u8 *nrm = base + (omd->vtx_cnt << 5);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
    }
#else
    spr->uv_buf = spr->nrm_buf + (omd->nrm_cnt << 4);
#endif
    op_md_vertex_point4_plus_ffx_fog(omd, req, spr);
    {
        s32 u0 = (s32)(sub->params[0].w * 16.0f);
        s32 u1 = envTex->width16 << 4;
        s32 u2 = envTex->height16 << 4;
        void *uv = spr->uv_buf;
        op_md_ref_uv_make(omd, req, spr, uv, u0, u1, u2);
    }
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    P1_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
next_prim:
    switch (prim->type) {
    case 0x10:
        spr->tag0 = 0x902DC00000008001UL;
        spr->reglist0 = 0x0000000412412412UL;
        spr->tex0 = envTex->tex0;
#ifdef REFLECTION_FOG_DRAW_UNPACK_PRIM_COLOR
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
#endif
        P1_MD_UV_SCROLL_AND_KICK_STATE(spr, g_OpTexSizeTable, req->uv_u, req->uv_v);
        count = prim->tri_cnt;
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        P1_MD_DRAW_TRIS_REFLECTION_FOG(prim, count, vtx_buf, nrm_buf, spr, REFLECTION_FOG_DRAW_VTX_SHIFT);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    default:
        break;
    }
    g_OpDrawStats.drawnTriangles += spr->tri_stat;
    dmaWaitGif();
    op_spr_free(0x1800);
}
