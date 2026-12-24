#include "common.h"
#include "ffx/model_draw.h"
#include "p1_md_vu0.h"

extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern void *op_md_spr_init(void *omd, void *req, void *spr);
extern void op_md_ref_uv_make(void *omd, void *req, void *spr, void *uv_buf, s32 a4, s32 a5, s32 a6);

extern u32 g_OpTexSizeTable[];

void P1_MD_4FD0_FUNC(P1MdOmd *omd, P1MdReq *req, P1MdArg2 *arg2, void *arg3, P1MdArg4Tex *arg4)
{
    s32 count;
    P1MdSprTex *spr;
    register void *nrm_buf __asm__("$22"); /* DEBT(REG): keep dead nrm_buf load in $s6 */
    P1MdPrim *prim;
    void *vtx_buf;
    u8 *uv_buf;

    (void)arg3;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s8..s2 */

    spr = op_spr_alloc(0x1800);
    omd->flags |= 4;
    req = op_md_spr_init(omd, req, spr);
    P1_MD_STORE_COLOR(req->color, spr);
    P1_MD_UNPACK_AMBIENT_COLOR(req->ambient, spr);
    uv_buf = spr->nrm_buf + (omd->nrm_cnt << 4);
    spr->uv_buf = uv_buf;
    P1_MD_TRANSFORM_VERTS_NOFOG(omd, req, spr);
    {
        s32 u0 = (s32)(arg2->scale * 16.0f);
        s32 u1 = arg4->u1 << 4;
        s32 u2 = arg4->u2 << 4;
        op_md_ref_uv_make(omd, req, spr, uv_buf, u0, u1, u2);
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
        spr->tex0 = arg4->tex0;
#ifdef P1_MD_4FD0_UNPACK_PRIM_COLOR
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
#endif
        P1_MD_UV_SCROLL_AND_KICK_STATE(spr, g_OpTexSizeTable, req->uv_u, req->uv_v);
        count = prim->tri_cnt;
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        P1_MD_DRAW_TRIS_4FD0(prim, count, vtx_buf, nrm_buf, spr, P1_MD_4FD0_VTX_SHIFT);
        goto next_prim; /* DEBT(GOTO): five loop forms are 4 to 28 bytes longer, a step that calls itself is not measured */
    default:
        break;
    }
    g_OpDrawStats.drawnTriangles += spr->tri_stat;
    p1MdWaitGif();
    op_spr_free(0x1800);
}
