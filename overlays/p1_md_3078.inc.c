#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/model_draw.h"
#include "p1_md_vu0.h"

extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern s32 op_ffxambient_to_omdambient(void);
extern void op_md_vertex_point4_plus_ffx_fog(void *omd, void *req, void *spr);
extern void P1_MD_3078_SUBFUNC(void *omd, void *req, void *spr);

extern u32 g_OpTexSizeTable[];
extern P1MdEnv g_OpMdGsEnvPacket[];

void P1_MD_3078_FUNC(P1MdOmd *omd, u8 *req_in, void *arg2, P1MdArg3 *arg3, P1MdArg4Range *arg4)
{
    u8 stack_pad[0xA0];
    P1MdSpr *spr;
    P1MdReq *req;
    void *nrm_buf;
    P1MdPrim *prim;
    register void *vtx_buf __asm__("$25");
    s32 fog;
    P1MdEnv *env;

    (void)arg2;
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
        float f1 = arg4->max_z;
        float f0 = f1 - arg4->min_z;
        float f2 = f0 * arg3->range44.a;
        float f3 = 0.05f;
        float f4 = 0.00390625f;
        s32 off8 = omd->vtx_off;
        s32 offc = omd->nrm_off;
        req->vtx_src = (u8 *)omd + off8;
        req->nrm_src = (u8 *)omd + offc;
        f0 *= f3;
        f2 *= f4;
        spr->f428 = f0;
        spr->f420 = f0;
        f1 -= f2;
        spr->f414 = f1;
        spr->f410 = f1 - f0;
        spr->f418 = f1 + f0;
    }

    {
        register u32 col __asm__("$6") = req->color;
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = op_ffxambient_to_omdambient();
    P1_MD_INIT_FOG_SPECULAR(spr->req.ambient, req->fog_alpha, fog, spr);
    {
        u8 *base = req->vtx_base;
        u8 *nrm = base + (omd->vtx_cnt << P1_MD_3078_VTX_SHIFT);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
    }
    op_md_vertex_point4_plus_ffx_fog(omd, req, spr);
    P1_MD_3078_SUBFUNC(omd, req, spr);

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
    {
        u_long128 q30 = env->q30;
        unsigned long r42 = GS_REG_ALPHA_1;
        unsigned long r5 = 5UL;
        unsigned long r8 = GS_REG_CLAMP_1;
        spr->alpha_reg = r42;
        spr->env_q30 = q30;
        spr->clamp_val = r5;
        spr->clamp_reg = r8;
    }

    P1_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
next_prim:
    switch (prim->type) {
    case MDC_TRIANGLE_GROUP:
#ifdef P1_MD_3078_UNPACK_PRIM_COLOR
        {
            unsigned long reglist = 0x0000000412412412UL;
            unsigned long tag0 = 0x903DC00000008001UL;
            unsigned long tag1 = 0x9035C00000008001UL;
            spr->tag0 = tag0;
            spr->tag1 = tag1;
            spr->reglist0 = reglist;
            spr->reglist1 = reglist;
        }
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
        spr->tex0_lo = prim->tex0_lo + req->tex_off_lo;
        spr->tex0_hi = prim->tex0_hi + (req->tex_off_hi << 5);
#else
        {
            unsigned long reglist = 0x0000000412412412UL;
            unsigned long tag0 = 0x902DC00000008001UL;
            unsigned long tag1 = 0x9025C00000008001UL;
            spr->tag0 = tag0;
            spr->tag1 = tag1;
            spr->reglist0 = reglist;
            spr->reglist1 = reglist;
            spr->tex0_lo = prim->tex0_lo + req->tex_off_lo;
            spr->tex0_hi = prim->tex0_hi + (req->tex_off_hi << 5);
        }
#endif
        {
            /* DEBT(TYPE): pinned $19/$8 hold both table pointers and s32 UV/tri_cnt values across asm blocks. */
            typedef union { u32 *p; s32 i; } Reg3078S3;
            typedef union { s32 *p; s32 i; } Reg3078T0;
            register Reg3078S3 s3_tmp __asm__("$19");
            register s32 uv_u __asm__("$9") = req->uv_u;
            register Reg3078T0 t0_tmp __asm__("$8");
            register s32 prev __asm__("$2");
            s3_tmp.p = g_OpTexSizeTable;
            t0_tmp.i = req->uv_v;
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, s3_tmp.p, uv_u, t0_tmp.i);
            s3_tmp.i = prim->tri_cnt;
            t0_tmp.p = &g_OpDrawStats.submittedQuads;
            prim++;
            prev = t0_tmp.p[1];
            t0_tmp.p[1] = prev + s3_tmp.i;
#ifdef P1_MD_3078_UNPACK_PRIM_COLOR
            P1_MD_DRAW_TRIS_3078(prim, s3_tmp.i, vtx_buf, nrm_buf, spr);
#else
            P1_MD_DRAW_TRIS_2FE0(prim, s3_tmp.i, vtx_buf, nrm_buf, spr);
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
    (void)stack_pad;
}
