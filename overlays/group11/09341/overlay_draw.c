#include "ffx/gs_regs.h"
#include "shared/ego/node/short_visit.h"
#include "shared/character/chr_vu0.h"
#include "ffx/dma_channel.h"
#include "shared/script/opus/lists_draw.h"
#include "shared/ego/draw/smoke_character_overlay.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"

#define GIF_CHCR (*(volatile u32 *)0x1000A000) /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
#define GIF_CHANNEL_BUSY 0x100

/* Starts the GIF channel on the packet from `start` to `end` in the scratchpad. */
static __inline__ void chr_gif_send(u8 *start, u8 *end)
{
    u8 *head = start - 0x10;

    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(start);
    DMA_GIF_QWC = (u32)(end - head) >> 4;
    GIF_CHCR = GIF_CHANNEL_BUSY;
}

/* Closes the current scratchpad GIF buffer and dispatches it once the channel is idle. */
static __inline__ void chr_flush(ChrSpr *spr)
{
    *(unsigned long *)spr->cur = 0x8000;
    while (GIF_CHCR & GIF_CHANNEL_BUSY) {
    }
    chr_gif_send(spr->buf_start, spr->cur);
}

/* Adds two RTL insns during loop pass 1 so only DMA_GIF_COMPLETE (4) is hoisted. */
static __inline__ u16 chr_index(const u16 *index)
{
    return *index;
}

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
    unsigned long tex0;
    float (*light_colors)[4];
    float (*light_directions)[4];
    u8 pad18[0x18];
    Vec *color;
    u8 pad34[0x10];
    float (*matrix)[4];
    void *payload;
    Vec *scale;
    float fogFullY;
    float fogEdgeY;
    unsigned long zbuf;
} DrawCtx;

typedef struct {
    float mtx[4][4];
    float pad40[4];
    DrawCtx ctx;
    float light_col[4][4];
    float light_dir[3][4];
    Vec color;
    Vec scale;
    EgoChrOvr *expiredDetach;
    EgoChrOvr *expiredCleanup;
    EgoChrOvr *clearedDetach;
    EgoChrOvr *clearedCleanup;
} DrawFrame;

extern s8 g_KeMdlClutBlockOfs[];
extern unsigned long g_GsEnvZbufEntry;
extern s32 g_update_paused;
extern float g_ego_world_screen_mtx[][4];
extern u_long128 g_chr_ovr_gif_consts[];
extern Copy16 g_vec4_ones;

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern float Ch_GetDataScale(struct Chr *);
extern int sceGsSetDefLoadImage(void *, s16, s16, s16, s16, s16, s16, s16);
extern s32 sceGsExecLoadImage(void *, void *);

extern int EgoChrOvr_cleanup(EgoChrOvr **);

static __inline__ float *light_get_color(s32 index, float *dst)
{
    Sg_LightGetColor(index, dst);
    return dst;
}

static __inline__ float *light_get_dir(s32 index, float *dst)
{
    Sg_LightGetDir(index, dst);
    dst[3] = 0.0f;
    return dst;
}

static __inline__ float *normalize_row(float *row)
{
    sceVu0Normalize(row, row);
    return row;
}

static __inline__ float *negate_row(float *row)
{
    sceVu0ScaleVector(row, row, -1.0f);
    return row;
}

static __inline__ float *transform_light(float *row, float (*mtx)[4])
{
    sceVu0ApplyMatrix(row, mtx, row);
    return row;
}

void EgoChrOvr_visit(EgoShortVisit *visitor)
{
    DrawFrame frame;
    EgoNode *root = visitor->cur;
    EgoChrOvr *node;
    float scale;
    float f94;
    float f98;

    if (root->mark == visitor->mark) {
        visitor->done = 0;
    } else {
        EgoNode *child = root->last;
        while (child != root) {
            visitor->cur = child;
            child = child->prev;
            EgoVisitShortNode(visitor->cur, visitor);
        }
        visitor->cur = root;
        root->mark = visitor->mark;
        visitor->done = 1;
    }

    if ((visitor->done & 1) == 0) {
        return;
    }

    node = (EgoChrOvr *)visitor->cur;
    if (g_update_paused == 0) {
        if (--node->countdown == -1) {
            frame.expiredDetach = node;
            EgoNode_detach(&frame.expiredDetach);
            frame.expiredCleanup = node;
            EgoChrOvr_cleanup(&frame.expiredCleanup);
            return;
        }
        if (node->flags & EGO_CHR_OVR_FOG_MOVES) {
            float v = node->fogEdgeY + node->fogEdgeYStep;
            node->fogEdgeY = v;
            if (node->fogEdgeYStep > 0.0f) {
                if (v > node->fogEdgeYGoal) {
                    node->fogEdgeY = node->fogEdgeYGoal;
                    node->flags &= ~EGO_CHR_OVR_FOG_MOVES;
                }
            } else {
                if (v < node->fogEdgeYGoal) {
                    node->fogEdgeY = node->fogEdgeYGoal;
                    node->flags &= ~EGO_CHR_OVR_FOG_MOVES;
                }
            }
        }
    }

    frame.color.copy = g_vec4_ones;
    frame.scale.copy = frame.color.copy;

    if (node->flags & EGO_CHR_OVR_LOAD_TEXTURE) {
        Ch_TextureLoadImage((struct Chr *)node->chr->chr, -1);
        Ch_TextureLoadClut((struct Chr *)node->chr->chr, -1);
    }

    if (node->flags & EGO_CHR_OVR_ALPHA_FADE) {
        s32 zero_cnt;
        s32 width;
        if (g_update_paused == 0) {
            node->progress -= node->step;
        }
        {
            s32 start = (s32)(node->progress * 256.0f);
            s32 i = start;
            s32 end;
            u8 *p;
            width = node->rampWidth;
            if (i < 0) {
                i = 0;
            }
            end = start + width;
            for (; i < 256 && i < end; i++) {
                p = node->clutData + ((i & 0xE0) << 2) + (g_KeMdlClutBlockOfs[i & 0x1F] << 2);
                p[3] = (u8)(s32)(((float)(i - start) / (float)width) * 128.0f);
            }
            end = i;
            zero_cnt = 0;
            for (; end < 256; end++) {
                p = node->clutData + ((end & 0xE0) << 2) + (g_KeMdlClutBlockOfs[end & 0x1F] << 2);
                p[3] = 0;
                zero_cnt++;
            }
        }
        sceGsSetDefLoadImage(node->loadImage, node->clutAddress, 4, node->clutFormat, 0, 0, 16, 16);
        FlushCache(0);
        sceGsExecLoadImage(node->loadImage, node->clutData);
        if (zero_cnt >= 256) {
            frame.clearedDetach = node;
            EgoNode_detach(&frame.clearedDetach);
            frame.clearedCleanup = node;
            EgoChrOvr_cleanup(&frame.clearedCleanup);
            return;
        }
    }

    light_get_color(0, frame.light_col[0]);
    light_get_color(1, frame.light_col[1]);
    light_get_color(2, frame.light_col[2]);
    light_get_color(3, frame.light_col[3]);

    light_get_dir(0, frame.light_dir[0]);
    light_get_dir(1, frame.light_dir[1]);
    light_get_dir(2, frame.light_dir[2]);

    sceVu0InversMatrix(frame.mtx, node->transform->worldMatrix);

    normalize_row(frame.mtx[0]);
    negate_row(frame.mtx[0]);
    normalize_row(frame.mtx[1]);
    negate_row(frame.mtx[1]);
    normalize_row(frame.mtx[2]);
    negate_row(frame.mtx[2]);

    transform_light(frame.light_dir[0], frame.mtx);
    transform_light(frame.light_dir[1], frame.mtx);
    transform_light(frame.light_dir[2], frame.mtx);

    sceVu0MulMatrix(frame.mtx, g_ego_world_screen_mtx, node->transform->worldMatrix);

    scale = Ch_GetDataScale((struct Chr *)node->chr->chr);
    frame.scale.values[3] = scale;

    {
        u8 *ctx = (u8 *)&frame.ctx;
        frame.ctx.tex0 = node->tex0;
        frame.ctx.payload = node->mdc;
        frame.ctx.zbuf = g_GsEnvZbufEntry;
        frame.ctx.color = &frame.color;
        f94 = node->fogEdgeY * scale * 10.0f;
        frame.ctx.fogEdgeY = f94;
        frame.ctx.scale = &frame.scale;
        frame.ctx.light_colors = frame.light_col;
        frame.ctx.light_directions = frame.light_dir;
        frame.ctx.matrix = frame.mtx;
        frame.ctx.fogFullY = f94 + node->fogBlendHeight * scale * 10.0f;
        {
            ChrSpr *spr;
            u8 *nrm_base;
            ChrTri *tri;
            u_long128 *tbl;
            u32 init_cnt;
            u32 mesh_cnt;

            spr = op_spr_alloc(0x39F0);

            {
                void *mtx;
                void *col;
                void *scl;
                spr->tex0_reg = GS_REG_TEX0_1;
                spr->buf_toggle = 0;
                spr->buf_start = spr->dma_buf[0];
                spr->buf_end = spr->dma_buf[1];
                spr->cur = spr->dma_buf[0];
                spr->gif_tag = g_chr_ovr_gif_consts[0];
                spr->fog_tex0 = frame.ctx.tex0;
                spr->fog_reg = GS_REG_TEX0_1;
                tbl = g_chr_ovr_gif_consts - 1;
                mtx = frame.ctx.matrix;
                col = frame.ctx.color;
                scl = frame.ctx.scale;
                CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scl, col, frame.ctx);
            }

            {
                ChrPayload *pl = frame.ctx.payload;
                spr->mesh = pl->meshes;
                init_cnt = (spr->mesh_cnt = pl->mesh_cnt);
            }

            if (init_cnt != 0) {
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
                        if (spr->prim->type != 0x10) {
                            goto flush_cur_live; /* goto: exit nested prim/mesh loops to DMA flush on non-triangle primitive */
                        }
                        tri = (ChrTri *)(spr->prim + 1);
                        for (spr->tri_cnt = spr->prim->tri_cnt; (s16)spr->tri_cnt > 0; spr->tri_cnt--) {
                            ChrVtx *v0, *v1, *v2;
                            u8 *limit = spr->buf_end - 0x10;

                            if ((u32)(limit - spr->cur) < 0x160U) {
                                chr_flush(spr);
                                spr->buf_toggle++;
                                spr->buf_start = spr->cur = spr->dma_buf[spr->buf_toggle & 1];
                                spr->buf_end = spr->cur + sizeof(spr->dma_buf[0]);
                            }
                            v0 = (ChrVtx *)spr->vtx_base + chr_index(&tri->i0);
                            v1 = (ChrVtx *)spr->vtx_base + tri->i1;
                            v2 = (ChrVtx *)spr->vtx_base + tri->i2;
                            spr->vp2_save = v2;
                            spr->st[0].u = tri->u0;
                            spr->st[0].v = tri->v0;
                            spr->st[1].u = tri->u1;
                            spr->st[1].v = tri->v1;
                            spr->st[2].u = tri->u2;
                            spr->st[2].v = tri->v2;
                            spr->vtx[0].x = v0->x;
                            spr->vtx[0].y = v0->y;
                            spr->vtx[0].z = v0->z;
                            spr->vtx[1].x = v1->x;
                            spr->vtx[1].y = v1->y;
                            spr->vtx[1].z = v1->z;
                            spr->vtx[2].x = v2->x;
                            spr->vtx[2].y = v2->y;
                            spr->vtx[2].z = v2->z;
                            spr->tex0 = ((unsigned long)spr->prim->tex0_hi << 32) | spr->prim->tex0_lo;
                            CHR_VU0_DRAW_TRI(spr, tri, nrm_base);
                            tri++;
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
            }

        flush_cur_live:
            if (spr->cur != spr->buf_start) {
                chr_flush(spr);
                while (GIF_CHCR & GIF_CHANNEL_BUSY) {
                }
            }
            op_spr_free(sizeof(ChrSpr));
        }
    }
}
