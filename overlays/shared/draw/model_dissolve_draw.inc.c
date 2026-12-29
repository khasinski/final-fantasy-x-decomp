#include "common.h"
#include "ffx/model_draw.h"
#include "model_draw_vu0.h"

extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern void *op_md_spr_init(void *omd, void *req, void *spr);
extern s32 op_ffxambient_to_omdambient(void);
extern void op_md_vertex_point4_plus_ffx_fog(void *omd, void *req, void *spr);

extern u32 g_OpTexSizeTable[];

s32 DISSOLVE_DRAW_FUNC(P1MdOmd *omd, P1MdReq *req, void *unusedSub, void *unusedNode, P1MdBreakState *state, s32 face)
{
    P1MdSprExt *spr;
    void *nrm_buf;
    P1MdPrim *prim;
    s32 count;
    void *vtx_buf;
    s32 fog;

    (void)unusedSub;
    (void)unusedNode;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s6..s3 */

    spr = op_spr_alloc(0x1800);
    req = op_md_spr_init(omd, req, spr);
    P1_MD_ZERO_QW(0x1E0, spr);
    P1_MD_STORE_COLOR(req->color, spr);
    fog = op_ffxambient_to_omdambient();
    P1_MD_INIT_FOG_SPECULAR(req->ambient, req->fog_alpha, fog, spr);
    {
        u8 *base = req->vtx_base;
        u8 *nrm = base + (omd->vtx_cnt << DISSOLVE_DRAW_VTX_SHIFT);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
    }
    op_md_vertex_point4_plus_ffx_fog(omd, req, spr);

    spr->pieceIndex = state->pieceIndex;
    spr->face = face;
    spr->pieces = (uptr)state->pieces;
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    P1_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
next_prim:
    switch (prim->type) {
    case 0x10:
        spr->tag0 = DISSOLVE_DRAW_TAG0;
        spr->reglist0 = 0x0000000412412412UL;
        spr->tag1 = DISSOLVE_DRAW_TAG1;
        spr->reglist1 = 0x0000000412412412UL;
        spr->tex0_lo = prim->tex0_lo + req->tex_off_lo;
        spr->tex0_hi = prim->tex0_hi + (req->tex_off_hi << 5);
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
        P1_MD_UV_SCROLL_AND_KICK_STATE(spr, g_OpTexSizeTable, req->uv_u, req->uv_v);
        count = prim->tri_cnt;
        g_OpDrawStats.submittedTriangles += count;
        prim++;
#ifdef DISSOLVE_DRAW_HAS_FOG
        P1_MD_DRAW_TRIS_DISSOLVE(prim, count, vtx_buf, nrm_buf, spr, DISSOLVE_DRAW_TAIL);
#else
        P1_MD_DRAW_TRIS_DISSOLVE_VTX16(prim, count, vtx_buf, nrm_buf, spr);
#endif
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    default:
        break;
    }
    dmaWaitGif();
    op_spr_free(0x1800);
    return spr->face;
}
