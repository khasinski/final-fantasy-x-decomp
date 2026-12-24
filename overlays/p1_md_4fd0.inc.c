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
    register s32 count __asm__("$19"); /* DEBT(REG): keep count in $s3 across UV scroll and draw asm */
    P1MdSprTex *spr;
    register void *nrm_buf __asm__("$22"); /* DEBT(REG): keep dead nrm_buf load in $s6 */
    P1MdPrim *prim;
    void *vtx_buf;
    u8 *uv_buf;
    register s32 prev __asm__("$2"); /* DEBT(REG): match $v0 stat-add allocation */

    (void)arg3;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s8..s2 */

    spr = op_spr_alloc(0x1800);
    omd->flags |= 4;
    req = op_md_spr_init(omd, req, spr);
    {
        register u32 col __asm__("$6") = req->color; /* DEBT(REG): pass color in $a2 */
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    {
        register u8 *amb_ptr __asm__("$7") = req->ambient; /* DEBT(REG): pass ambient ptr in $a3 */
        P1_MD_UNPACK_AMBIENT_COLOR(amb_ptr, spr);
    }
    {
        register s32 n_off __asm__("$4") = omd->nrm_cnt << 4; /* DEBT(REG): keep nrm_cnt shift in $a0 */
        uv_buf = spr->nrm_buf + n_off;
    }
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
    case MDC_TRIANGLE_GROUP:
        {
            unsigned long tag0 = 0x902DC00000008001UL;
            unsigned long reglist = 0x0000000412412412UL;
#ifdef P1_MD_4FD0_UNPACK_PRIM_COLOR
            register unsigned long tex0 __asm__("$4"); /* DEBT(REG): match tex0 register ($a0) */
#else
            register unsigned long tex0 __asm__("$6"); /* DEBT(REG): match tex0 register ($a2) */
#endif
            spr->tag0 = tag0;
            spr->reglist0 = reglist;
            tex0 = arg4->tex0;
            spr->tex0 = tex0;
        }
#ifdef P1_MD_4FD0_UNPACK_PRIM_COLOR
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
#endif
        {
            register s32 *r8 __asm__("$8") = (s32 *)g_OpTexSizeTable; /* DEBT(REG): pass uv_tab in $t0 */
            register s32 uv_v __asm__("$9"); /* DEBT(REG): pass uv_v in $t1 */
            count = req->uv_u;
            uv_v = req->uv_v;
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, r8, count, uv_v);
            r8 = &g_OpDrawStats.submittedQuads;
            count = prim->tri_cnt;
            prev = r8[1];
            r8[1] = prev + count;
        }
        prim++;
        P1_MD_DRAW_TRIS_4FD0(prim, count, vtx_buf, spr, P1_MD_4FD0_VTX_SHIFT);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
    default:
        break;
    }
    {
        s32 *st = &g_OpDrawStats.submittedQuads;
        s32 n = spr->tri_stat;
        prev = st[4];
        st[4] = prev + n;
    }
    __asm__("" : : "r"(nrm_buf)); /* DEBT(ORDER): preserve original dead nrm_buf load into $s6 */
    P1_MD_WAIT_DMA_END();
    op_spr_free(0x1800);
}
