#include "common.h"
#include "ffx/model_draw.h"
#include "p1_md_vu0.h"

extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern void *op_md_spr_init(void *omd, void *req, void *spr);
extern s32 op_ffxambient_to_omdambient(void);
extern void op_matrix_light4_vector(void *dst, void *a1, void *a2);
extern void op_md_normal_light4_plus_ffx(void *omd, void *req, void *spr);


u16 P1_MD_5F98_FUNC(void *omdArg, void *reqArg, void *arg2, void *arg3Arg)
{
    register P1MdReq *req __asm__("$18") = reqArg;
    P1MdArg3 *arg3 = arg3Arg;
    P1MdOmd *omd = omdArg;
    P1MdSpr *spr;
    register void *nrm_buf __asm__("$21");
    P1MdPrim *prim;
    void *vtx_buf;
    s32 fog;

    (void)arg2;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s5..s3 */

    spr = op_spr_alloc(0x1800);
    {
        u32 f = omd->flags;
        omd->flags = f | 4;
    }
    req = op_md_spr_init(omd, req, spr);
    __asm__("" : "+r"(req)); /* DEBT(ORDER): keep req in $s2 */
    {
        register u32 col __asm__("$6") = req->color;
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = op_ffxambient_to_omdambient();
    P1_MD_INIT_FOG_SPECULAR(req->ambient, req->fog_alpha, fog, spr);

    {
        float f1 = 0.05f;
        float g;
        u8 *base;
        void *a0_dst = spr->mtx_dst;
        void *m1;
        void *m2;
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
        m1 = req->m1;
        {
            s32 n12 = omd->vtx_cnt;
            spr->vtx_buf = base;
            n12 <<= P1_MD_5F98_VTX_SHIFT;
            m2 = req->m2;
            base += n12;
        }
        spr->nrm_buf = base;
        base += omd->nrm_cnt << 4;
        spr->uv_buf = base;
        op_matrix_light4_vector(a0_dst, m1, m2);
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
    register u32 c_2_0 __asm__("$2");
    case MDC_TRIANGLE_GROUP:
#ifdef P1_MD_5F98_HAS_FOG
        {
            u32 c128 = 0x43000000;
            register unsigned long tag0 __asm__("$4") = 0x903DC00000008001UL;
            unsigned long reglist = 0x0000000412412412UL;
            register u32 t8 __asm__("$3");
            spr->prim_col[0] = c128;
            spr->prim_col[1] = c128;
            spr->prim_col[2] = c128;
            spr->prim_col[3] = c128;
            spr->tag0 = tag0;
            t8 = prim->tex0_lo;
            spr->reglist0 = reglist;
            spr->tex0_lo = t8;
            c_2_0 = prim->tex0_hi;
            spr->tex0_hi = c_2_0;
        }
#else
        {
            u32 t8 = prim->tex0_lo;
            spr->tag0 = 0x902DC00000008001UL;
            spr->tex0_lo = t8;
            spr->reglist0 = 0x0000000412412412UL;
            c_2_0 = prim->tex0_hi;
            spr->tex0_hi = c_2_0;
        }
#endif
        P1_MD_KICK_STATE_ZERO_UV(spr);
        {
            s32 count = prim->tri_cnt;
            register s32 *st __asm__("$8") = &g_OpDrawStats.submittedQuads;
            prim++;
            c_2_0 = st[1];
            st[1] = c_2_0 + count;
#ifdef P1_MD_5F98_HAS_FOG
            P1_MD_DRAW_TRIS_3078(prim, count, vtx_buf, nrm_buf, spr);
#else
            P1_MD_DRAW_TRIS_2FE0(prim, count, vtx_buf, nrm_buf, spr);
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
    return spr->h430;
}
