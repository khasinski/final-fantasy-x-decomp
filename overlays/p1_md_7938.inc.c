#include "common.h"
#include "ffx/model_draw.h"
#include "p1_md_vu0.h"

extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern void *op_md_spr_init(void *omd, void *req, void *spr);
extern s32 op_ffxambient_to_omdambient(void);
extern void op_md_vertex_point4_plus_ffx_fog(void *omd, void *req, void *spr);

extern u32 g_OpTexSizeTable[];

s32 P1_MD_7938_FUNC(void *omdArg, void *reqArg, void *arg2, void *arg3, void *arg4Arg, s32 arg5Arg)
{
    P1MdReq *req = reqArg;
    s32 arg5 = arg5Arg;
    P1MdArg4Range *arg4 = arg4Arg;
    P1MdOmd *omd = omdArg;
    P1MdSprExt *spr;
    register void *nrm_buf __asm__("$22");
    P1MdPrim *prim;
    void *vtx_buf;
    s32 fog;

    (void)arg2;
    (void)arg3;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s6..s3 */

    spr = op_spr_alloc(0x1800);
    req = op_md_spr_init(omd, req, spr);
    P1_MD_ZERO_QW(0x1E0, spr);
    {
        register u32 col __asm__("$6") = req->color;
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = op_ffxambient_to_omdambient();
    P1_MD_INIT_FOG_SPECULAR(req->ambient, req->fog_alpha, fog, spr);
    {
        u8 *base = req->vtx_base;
        u8 *nrm = base + (omd->vtx_cnt << P1_MD_7938_VTX_SHIFT);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
    }
    op_md_vertex_point4_plus_ffx_fog(omd, req, spr);

    spr->u420 = arg4->u0C;
    spr->s424 = arg5;
    spr->u430.p = arg4->data30;
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    P1_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
next_prim:
    switch (prim->type) {
    case MDC_TRIANGLE_GROUP:
        {
            unsigned long reglist = 0x0000000412412412UL;
            u32 off0 = req->tex_off_lo;
            register u32 off1 __asm__("$3") = req->tex_off_hi; /* DEBT(REG): swap $v1/$a0 */
            spr->tag0 = P1_MD_7938_TAG0;
            spr->reglist0 = reglist;
            spr->tag1 = P1_MD_7938_TAG1;
            spr->reglist1 = reglist;
            spr->tex0_lo = prim->tex0_lo + off0;
            spr->tex0_hi = prim->tex0_hi + (off1 << 5);
        }
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
        {
            register void *t0_tmp __asm__("$8") = g_OpTexSizeTable;
            register s32 s3_tmp __asm__("$19") = req->uv_u;
            register s32 uv_v __asm__("$9") = req->uv_v;
            register s32 prev __asm__("$2");
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, (u32 *)t0_tmp, s3_tmp, uv_v);
            s3_tmp = prim->tri_cnt;
            t0_tmp = &g_OpDrawStats.submittedQuads;
            prim++;
            prev = ((s32 *)t0_tmp)[1];
            ((s32 *)t0_tmp)[1] = prev + s3_tmp;
#ifdef P1_MD_7938_HAS_FOG
            P1_MD_DRAW_TRIS_7938(prim, s3_tmp, vtx_buf, nrm_buf, spr, P1_MD_7938_TAIL);
#else
            P1_MD_DRAW_TRIS_73A8(prim, s3_tmp, vtx_buf, nrm_buf, spr);
#endif
        }
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
    default:
        break;
    }
wait_dma:
    if (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: GIF DMA D2_CHCR, bit 8 = STR (HW MMIO) */
        goto wait_dma; /* DEBT(GOTO): DMA polling loop; while loop likely original */
    }
    op_spr_free(0x1800);
    return spr->s424;
}
