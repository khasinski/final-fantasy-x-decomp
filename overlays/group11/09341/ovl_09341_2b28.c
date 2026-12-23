#include "p6_short_visit.h"
#include "chr_vu0.h"
#include "p1_overlay.h"

typedef struct {
    u8 pad[0x58];
    P1Chr *chr;
} EffectOwner;

typedef struct EgoChrOvr {
    EgoClass *klass;
    u8 pad04[4];
    struct EgoChrOvr *next;
    u8 pad0C[4];
    struct EgoChrOvr *child;
    u8 pad14[6];
    u8 visit_stamp;
    u8 pad1B[5];
    u8 tex_buf[0x60];
    unsigned long q80;
    EffectOwner *owner;
    struct {
        u8 pad00[0xA0];
        float matrix[4][4];
    } *transform;
    void *payload;
    float f94;
    float f98;
    float f9C;
    float fA0;
    float fA4;
    float fA8;
    u8 *clut;
    s16 hB0;
    u8 padB2[2];
    u16 flags;
    u8 padB6[2];
    u16 ramp_width;
    s16 countdown;
    u8 bBC;
} EgoChrOvr;

typedef struct {
    EgoChrOvr *node;
    u8 active;
    u8 stamp;
} Visitor;

typedef struct {
    unsigned long a;
    unsigned long b;
} Copy16;

typedef union {
    Copy16 copy;
    float values[4];
} Vec;

typedef struct {
    u8 pad00[8];
    unsigned long q08;
    float (*light_colors)[4];
    float (*light_directions)[4];
    u8 pad18[0x18];
    Vec *vector30;
    u8 pad34[0x10];
    float (*matrix)[4];
    void *payload;
    Vec *vector4C;
    float f50;
    float f54;
    unsigned long q58;
} DrawCtx;

typedef struct {
    float mtx[4][4];
    float pad40[4];
    DrawCtx ctx;
    float light_col[4][4];
    float light_dir[3][4];
    Vec v120;
    Vec v130;
    EgoChrOvr *arg1;
    EgoChrOvr *arg2;
    EgoChrOvr *arg3;
    EgoChrOvr *arg4;
} DrawFrame;

extern s8 g_KeMdlClutBlockOfs[];
extern unsigned long D_006F2D10;
extern s32 D_01B00040;
extern float D_01B00960[][4];
extern u_long128 D_01B014C0[];
extern Copy16 D_01B0DEF0;

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern float Ch_GetDataScale(P1Chr *);
extern void *op_spr_alloc(s32 size);
extern void op_spr_free(s32 size);
extern void sceGsSetDefLoadImage(void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 sceGsExecLoadImage(void *, void *);
extern void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern void sceVu0MulMatrix(float (*)[4], float (*)[4], float (*)[4]);
extern void sceVu0Normalize(float *, float *);
extern void sceVu0InversMatrix(float (*)[4], float (*)[4]);
extern void sceVu0ScaleVector(float *, float *, float);
extern void FlushCache(s32);

extern void EgoChrOvr_cleanup(EgoChrOvr **);
extern void EgoNode_detach(EgoChrOvr **);

/* Keep repeated stack addresses local to each vector-library call. */
static __inline__ DrawFrame *draw_frame(DrawFrame *frame)
{
    register DrawFrame *base __asm__("$29") = frame; /* DEBT(REG): pin to $sp to block cross-call CSE */
    __asm__ volatile("" : "+r"(base)); /* DEBT(ORDER): keep stack address local to each call */
    return base;
}

#define NORMALIZE_ROW(stack, index)                                                                \
    {                                                                                              \
        float *row = draw_frame(stack)->mtx[index];                                                \
        sceVu0Normalize(row, row);                                                                   \
    }

#define NEGATE_ROW(stack, index)                                                                   \
    {                                                                                              \
        float *row = draw_frame(stack)->mtx[index];                                                \
        {                                                                                          \
            float factor = -1.0f;                                                                  \
            __asm__ volatile("" : "+f"(factor)); /* DEBT(ORDER): keep -1.0f local to each call */  \
            sceVu0ScaleVector(row, row, factor);                                                       \
        }                                                                                          \
    }

#define TRANSFORM_LIGHT(stack, index)                                                              \
    {                                                                                              \
        float *row = draw_frame(stack)->light_dir[index];                                          \
        DrawFrame *fm = (stack);                                                                   \
        sceVu0ApplyMatrix(row, fm->mtx, row);                                                          \
    }

typedef union {
    u8 *p;
    s32 i;
} Reg2B28; /* DEBT(TYPE): splitting $3/$5/$6/$8 into separate int and pointer vars alters CLUT/DMA reg allocation */

void EgoChrOvr_visit(Visitor *visitor)
{
    register Reg2B28 r_3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
    register Reg2B28 r_5 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc allocation */
    register Reg2B28 r_6 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc allocation */
    register s32 r_7 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc allocation */
    register Reg2B28 r_8 __asm__("$8"); /* DEBT(REG): pin to match ee-gcc allocation */
    DrawFrame frame;
    EgoChrOvr *root = visitor->node;
    EgoChrOvr *node;
    float scale;
    float f94;
    float f98;

    if (root->visit_stamp == visitor->stamp) {
        visitor->active = 0;
    } else {
        EgoChrOvr *child = root->child;
        while (child != root) {
            visitor->node = child;
            child = child->next;
            visitor->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)visitor);
        }
        visitor->node = root;
        root->visit_stamp = visitor->stamp;
        visitor->active = 1;
    }

    if ((visitor->active & 1) == 0) {
        return;
    }

    node = visitor->node;
    if (D_01B00040 == 0) {
        if (--node->countdown == -1) {
            frame.arg1 = node;
            EgoNode_detach(&frame.arg1);
            frame.arg2 = node;
            EgoChrOvr_cleanup(&frame.arg2);
            return;
        }
        if (node->flags & 4) {
            float v = node->f94 + node->fA0;
            node->f94 = v;
            if (node->fA0 > 0.0f) {
                if (v > node->f9C) {
                    node->f94 = node->f9C;
                    node->flags &= ~4;
                }
            } else {
                if (v < node->f9C) {
                    node->f94 = node->f9C;
                    node->flags &= ~4;
                }
            }
        }
    }

    frame.v120.copy = D_01B0DEF0;
    frame.v130.copy = frame.v120.copy;

    if (node->flags & 2) {
        Ch_TextureLoadImage(node->owner->chr, -1);
        Ch_TextureLoadClut(node->owner->chr, -1);
    }

    if (node->flags & 8) {
        s32 zero_cnt;
        s32 width;
        if (D_01B00040 == 0) {
            node->fA4 -= node->fA8;
        }
        r_8.i = (s32)(node->fA4 * 256.0f);
        r_6.i = r_8.i;
        __asm__("" : "+r"(r_6)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        if (r_6.i < 0) {
            r_6.i = 0;
        }
        width = node->ramp_width;
        for (; r_6.i < 256 && r_6.i < r_8.i + width; r_6.i++) {
            u8 *p = node->clut + ((r_6.i & 0xE0) << 2);
            p += g_KeMdlClutBlockOfs[r_6.i & 0x1F] << 2;
            p[3] = (u8)(s32)(((float)(r_6.i - r_8.i) / (float)width) * 128.0f);
        }
        {
            s32 cond;
            r_7 = r_6.i;
            cond = (r_7 < 256);
            zero_cnt = 0;
            if (cond) {
                do {
                    u8 *p;
                    r_5.i = g_KeMdlClutBlockOfs[r_7 & 0x1F];
                    p = node->clut + ((r_7 & 0xE0) << 2);
                    r_5.p = p + (r_5.i << 2);
                    __asm__("" : "+r"(r_5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    r_5.p[3] = 0;
                    zero_cnt++;
                    r_7++;
                } while (r_7 < 256);
            }
        }
        sceGsSetDefLoadImage(node->tex_buf, node->hB0, 4, node->bBC, 0, 0, 16, 16);
        FlushCache(0);
        sceGsExecLoadImage(node->tex_buf, node->clut);
        if (zero_cnt >= 256) {
            frame.arg3 = node;
            EgoNode_detach(&frame.arg3);
            frame.arg4 = node;
            EgoChrOvr_cleanup(&frame.arg4);
            return;
        }
    }

    {
        int index = 0;
        register DrawFrame *fm __asm__("$29") = &frame; /* DEBT(REG): pin to match ee-gcc allocation */
        Sg_LightGetColor(index, fm->light_col[0]);
    }
    Sg_LightGetColor(1, draw_frame(&frame)->light_col[1]);
    Sg_LightGetColor(2, draw_frame(&frame)->light_col[2]);
    Sg_LightGetColor(3, draw_frame(&frame)->light_col[3]);

    Sg_LightGetDir(0, draw_frame(&frame)->light_dir[0]);
    draw_frame(&frame)->light_dir[0][3] = 0.0f;
    Sg_LightGetDir(1, draw_frame(&frame)->light_dir[1]);
    draw_frame(&frame)->light_dir[1][3] = 0.0f;
    Sg_LightGetDir(2, draw_frame(&frame)->light_dir[2]);
    draw_frame(&frame)->light_dir[2][3] = 0.0f;

    sceVu0InversMatrix(frame.mtx, node->transform->matrix);

    NORMALIZE_ROW(&frame, 0);
    NEGATE_ROW(&frame, 0);
    NORMALIZE_ROW(&frame, 1);
    NEGATE_ROW(&frame, 1);
    NORMALIZE_ROW(&frame, 2);
    NEGATE_ROW(&frame, 2);

    TRANSFORM_LIGHT(&frame, 0);
    TRANSFORM_LIGHT(&frame, 1);
    TRANSFORM_LIGHT(&frame, 2);

    sceVu0MulMatrix(frame.mtx, D_01B00960, node->transform->matrix);

    scale = Ch_GetDataScale(node->owner->chr);
    frame.v130.values[3] = scale;

    {
        u8 *ctx = (u8 *)&frame.ctx;
        frame.ctx.q08 = node->q80;
        frame.ctx.payload = node->payload;
        frame.ctx.q58 = D_006F2D10;
        frame.ctx.vector30 = &frame.v120;
        f94 = node->f94 * scale * 10.0f;
        frame.ctx.f54 = f94;
        frame.ctx.vector4C = &frame.v130;
        frame.ctx.light_colors = frame.light_col;
        frame.ctx.light_directions = frame.light_dir;
        frame.ctx.matrix = frame.mtx;
        frame.ctx.f50 = f94 + node->f98 * scale * 10.0f;
        {
            ChrSpr *spr;
            u8 *nrm_base;
            ChrTri *tri;
            register ChrPrim *prim __asm__("$9"); /* DEBT(REG): pin to match ee-gcc allocation */
            ChrTri *next_tri;
            u_long128 *tbl;
            u32 init_cnt;
            u32 mesh_cnt;

            spr = op_spr_alloc(0x39F0);

            {
                void *mtx;
                void *col;
                void *scl;
                spr->tex0_reg = 6UL;
                spr->buf_toggle = 0;
                spr->buf_start = spr->dma_buf[0];
                spr->buf_end = spr->dma_buf[1];
                spr->cur = spr->dma_buf[0];
                spr->gif_tag = D_01B014C0[0];
                spr->fog_tex0 = frame.ctx.q08;
                spr->fog_reg = 6UL;
                tbl = D_01B014C0 - 1;
                mtx = frame.ctx.matrix;
                col = frame.ctx.vector30;
                scl = frame.ctx.vector4C;
                CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scl, col, frame.ctx);
            }

            {
                ChrPayload *pl = frame.ctx.payload;
                spr->mesh = pl->meshes;
                init_cnt = (spr->mesh_cnt = pl->mesh_cnt);
            }

            if (init_cnt != 0) {
                r_8.p = spr->cur;
                do {
                    ChrMesh *mesh = spr->mesh;
                    ChrModel *model;
                    u8 *vtx;
                    ChrPrim *pr;
                    u32 offC;
                    CHR_VU0_MUL_MTX(spr, mesh->local_mtx);
                    model = mesh->model;
                    vtx = (u8 *)model + model->vtx_off;
                    pr = (ChrPrim *)((u8 *)model + model->prim_off);
                    offC = model->nrm_off;
                    spr->vtx_base = vtx;
                    spr->prim = pr;
                    nrm_base = (u8 *)model + offC;
                    spr->model = model;
                    do {
                        s32 tri_cnt;
                        prim = spr->prim;
                        if (prim->type != 0x10) {
                            goto flush_cur_live; /* goto: exit nested prim/mesh loops to DMA flush on non-triangle primitive */
                        }
                        tri = (ChrTri *)(prim + 1);
                        tri_cnt = prim->tri_cnt;
                        spr->tri_cnt = tri_cnt;
                        if ((tri_cnt << 16) > 0) {
                            /* volatile: EE DMA GIF channel & D_STAT MMIO registers (HW MMIO) */
                            register volatile u32 *d_stat __asm__("$22") = (volatile u32 *)0x1000E010; /* DEBT(REG): pin to match ee-gcc allocation */
                            register volatile u32 *d2_madr __asm__("$21") = (volatile u32 *)0x1000A010; /* DEBT(REG): pin to match ee-gcc allocation */
                            register volatile u32 *d2_qwc __asm__("$20") = (volatile u32 *)0x1000A020; /* DEBT(REG): pin to match ee-gcc allocation */
                            register volatile u32 *d2_chcr __asm__("$19") = (volatile u32 *)0x1000A000; /* DEBT(REG): pin to match ee-gcc allocation */
                            u32 c4 = 4;
                            goto tri_loop_entry; /* DEBT(GOTO): rotated loop entry; structured loop likely original */
                            do {
                                prim = spr->prim;
                                r_8.p = spr->cur;
                            tri_loop_entry:
                                {
                                    u8 *lim = spr->buf_end - 0x10;
                                    register u32 i0 __asm__("$24"); /* DEBT(REG): pin to match ee-gcc allocation */
                                    u32 i1;
                                    u32 i2;
                                    u32 u0;
                                    u32 v0;
                                    u32 u1;
                                    u32 v1;
                                    register u32 u2 __asm__("$17"); /* DEBT(REG): pin to match ee-gcc allocation */
                                    register u32 v2 __asm__("$18"); /* DEBT(REG): pin to match ee-gcc allocation */
                                    ChrVtx *vp0;
                                    ChrVtx *vp1;
                                    ChrVtx *vp2;
                                    if ((u32)(lim - r_8.p) < 0x160U) {
                                        u8 *buf_start;
                                        u32 toggle;
                                        u8 *new_buf;
                                        *(unsigned long *)r_8.p = 0x8000UL;
                                        next_tri = tri + 1;
                                        buf_start = spr->buf_start;
                                        i0 = tri->i0;
                                        r_6.p = spr->vtx_base;
                                        i1 = tri->i1;
                                        i2 = tri->i2;
                                        u0 = tri->u0;
                                        v0 = tri->v0;
                                        u1 = tri->u1;
                                        v1 = tri->v1;
                                        u2 = tri->u2;
                                        v2 = tri->v2;
                                        while (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
                                        }
                                        __asm__("" : "+r"(buf_start), "+r"(i0), "+r"(i1), "+r"(i2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                        r_3.p = buf_start - 0x10;
                                        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                        {
                                            u32 madr = 0x80000000U;
                                            u32 qwc;
                                            u32 c256;
                                            *d_stat = c4;
                                            madr = (u32)(uptr)buf_start | madr;
                                            qwc = (u32)(r_8.p - r_3.p);
                                            *d2_madr = madr;
                                            qwc >>= 4;
                                            c256 = 0x100;
                                            *d2_qwc = qwc;
                                            r_5.i = 0x1C00;
                                            __asm__ volatile("" : "+r"(c256) : "r"(r_5), "r"(qwc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                            *d2_chcr = c256;
                                            toggle = spr->buf_toggle + 1;
                                            spr->buf_toggle = toggle;
                                            new_buf = (u8 *)spr + ((toggle & 1) * (u32)r_5.i + 0x1E0);
                                        }
                                        spr->cur = new_buf;
                                        spr->buf_start = new_buf;
                                        spr->buf_end = new_buf + 0x1C00;
                                    } else {
                                        i0 = tri->i0;
                                        next_tri = tri + 1;
                                        r_6.p = spr->vtx_base;
                                        i1 = tri->i1;
                                        i2 = tri->i2;
                                        u0 = tri->u0;
                                        v0 = tri->v0;
                                        u1 = tri->u1;
                                        v1 = tri->v1;
                                        u2 = tri->u2;
                                        v2 = tri->v2;
                                    }
                                    {
                                        register u32 o0 __asm__("$2") = i0 << 4; /* DEBT(REG): pin to match ee-gcc allocation */
                                        register u32 o1 __asm__("$4") = i1 << 4; /* DEBT(REG): pin to match ee-gcc allocation */
                                        r_3.i = (s32)(i2 << 4);
                                        vp0 = (ChrVtx *)(r_6.p + o0);
                                        vp1 = (ChrVtx *)(r_6.p + o1);
                                        vp2 = (ChrVtx *)(r_6.p + (u32)r_3.i);
                                        spr->st[0].u = u0;
                                        spr->st[0].v = v0;
                                        spr->st[1].u = u1;
                                        spr->st[1].v = v1;
                                        spr->st[2].u = u2;
                                        spr->st[2].v = v2;
                                        spr->vtx[0].x = vp0->x;
                                        spr->vtx[0].y = vp0->y;
                                        spr->vtx[0].z = vp0->z;
                                        spr->vp2_save = vp2;
                                        spr->vtx[1].x = vp1->x;
                                        spr->vtx[1].y = vp1->y;
                                        spr->vtx[1].z = vp1->z;
                                        spr->vtx[2].x = vp2->x;
                                        spr->vtx[2].y = vp2->y;
                                        spr->vtx[2].z = vp2->z;
                                    }
                                    spr->tex0 = ((unsigned long)prim->tex0_hi << 32) | (unsigned long)prim->tex0_lo;
                                    CHR_VU0_DRAW_TRI(spr, tri, nrm_base);
                                    tri = next_tri;
                                }
                                {
                                    s32 tc = spr->tri_cnt - 1;
                                    spr->tri_cnt = tc;
                                    tri_cnt = tc;
                                }
                            } while ((tri_cnt << 16) > 0);
                            r_8.p = spr->cur;
                        }
                        spr->prim = (ChrPrim *)tri;
                    } while (((ChrPrim *)tri)->type != -1);
                    {
                        u32 rem = spr->mesh_cnt - 1;
                        spr->mesh++;
                        spr->mesh_cnt = rem;
                        mesh_cnt = rem & 0xFF;
                    }
                } while (mesh_cnt != 0);
            } else {
                r_8.p = spr->cur;
            }

        flush_cur_live:
            {
                u8 *buf_start = spr->buf_start;
                if (r_8.p != buf_start) {
                    *(unsigned long *)r_8.p = 0x8000UL;
                    while (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
                    }
                    __asm__("" : "+r"(buf_start) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    r_6.p = buf_start - 0x10;
                    __asm__("" : "+r"(r_6)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    {
                        u32 v_stat = 4;
                        volatile u32 *r_madr = (volatile u32 *)0x1000A010; /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
                        u32 v_madr = (u32)(uptr)buf_start | 0x80000000U;
                        *((volatile u32 *)0x1000E010) = v_stat; /* volatile: DMA D_STAT (HW MMIO) */
                        *r_madr = v_madr;
                    }
                    *(volatile u32 *)0x1000A020 = (u32)(r_8.p - r_6.p) >> 4; /* volatile: DMA D2_QWC (GIF) (HW MMIO) */
                    *(volatile u32 *)0x1000A000 = 0x100; /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
                    while (*(volatile u32 *)0x1000A000 & 0x100) { /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
                    }
                }
            }
            op_spr_free(sizeof(ChrSpr));
        }
    }
}
