#include "common.h"
#include "ffx/model_draw.h"
#include "p1_md_vu0.h"

extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern void *op_md_spr_init(void *omd, void *req, void *spr);
extern s32 op_ffxambient_to_omdambient(void);
extern void op_matrix_light4_vector(void *dst, void *a1, void *a2);
extern void op_md_normal_light4_plus_ffx(void *omd, void *req, void *spr);


u16 P1_MD_5F98_FUNC(P1MdOmd *omd, P1MdReq *req, void *arg2, P1MdArg3 *arg3)
{
    P1MdSpr *spr;
    void *nrm_buf;
    P1MdPrim *prim;
    void *vtx_buf;
    s32 fog;

    (void)arg2;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s5..s3 */

    spr = op_spr_alloc(0x1800);
    omd->flags |= 4;
    req = op_md_spr_init(omd, req, spr);
    P1_MD_STORE_COLOR(req->color, spr);
    fog = op_ffxambient_to_omdambient();
    P1_MD_INIT_FOG_SPECULAR(req->ambient, req->fog_alpha, fog, spr);

    {
        float f1 = 0.05f;
        float g;
        u8 *base;
        u8 *nrm;
#ifdef P1_MD_5F98_HAS_FOG
        spr->f414 = arg3->range94.a;
        base = req->vtx_base;
        g = arg3->range94.b;
#else
        spr->f414 = arg3->range44.a;
        base = req->vtx_base;
        g = arg3->range44.b;
#endif
        spr->f418 = g;
        spr->f424 = f1;
        spr->f428 = f1;
        nrm = base + (omd->vtx_cnt << P1_MD_5F98_VTX_SHIFT);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
        op_matrix_light4_vector(spr->mtx_dst, req->m1, req->m2);
    }

#ifdef P1_MD_5F98_HAS_FOG
    P1_MD_TRANSFORM_VERTS_5F98(omd, req, spr);
#else
    P1_MD_TRANSFORM_VERTS_5E50(omd, req, spr);
#endif
    op_md_normal_light4_plus_ffx(omd, req, spr);

    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    P1_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
next_prim:
    switch (prim->type) {
    case 0x10:
#ifdef P1_MD_5F98_HAS_FOG
        spr->prim_col[0] = 0x43000000;
        spr->prim_col[1] = 0x43000000;
        spr->prim_col[2] = 0x43000000;
        spr->prim_col[3] = 0x43000000;
        spr->tag0 = 0x903DC00000008001UL;
        spr->reglist0 = 0x0000000412412412UL;
        spr->tex0_lo = prim->tex0_lo;
        spr->tex0_hi = prim->tex0_hi;
#else
        spr->tag0 = 0x902DC00000008001UL;
        spr->reglist0 = 0x0000000412412412UL;
        spr->tex0_lo = prim->tex0_lo;
        spr->tex0_hi = prim->tex0_hi;
#endif
        P1_MD_ZERO_QW(0x360, spr); /* no scroll of the texture */
        P1_MD_KICK_STATE(spr);
        {
            s32 count = prim->tri_cnt;

            g_OpDrawStats.submittedTriangles += count;
            prim++;
#ifdef P1_MD_5F98_HAS_FOG
            P1_MD_DRAW_TRIS_3078(prim, count, vtx_buf, nrm_buf, spr);
#else
            P1_MD_DRAW_TRIS_2FE0(prim, count, vtx_buf, nrm_buf, spr);
#endif
        }
        goto next_prim; /* DEBT(GOTO): five loop forms are 4 to 28 bytes longer, a step that calls itself is not measured */
    default:
        break;
    }
    p1MdWaitGif();
    op_spr_free(0x1800);
    return spr->h430;
}
