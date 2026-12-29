#include "common.h"
#include "shared/character/chr_vu0.h"
#include "ffx/dma_channel.h"
#include "shared/battle/resident_api.h"

#define GIF_CHCR (*(volatile u32 *)0x1000A000) /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
#define GIF_CHANNEL_BUSY 0x100 /* STR of CHCR */

extern u_long128 g_chr_ovr_gif_consts[];

/* Starts the GIF channel on the packet from `start` to `end` in the scratchpad; the GIF tag lies in front of it. */
static __inline__ void chr_gif_send(u8 *start, u8 *end)
{
    u8 *head = start - 0x10;

    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(start);
    DMA_GIF_QWC = (u32)(end - head) >> 4;
    GIF_CHCR = GIF_CHANNEL_BUSY;
}

/* Closes the current buffer and sends it as soon as the channel is free. */
static __inline__ void chr_flush(ChrSpr *spr)
{
    *(unsigned long *)spr->cur = 0x8000; /* GIF tag without data, EOP */
    while (GIF_CHCR & GIF_CHANNEL_BUSY) {
    }
    chr_gif_send(spr->buf_start, spr->cur);
}

static __inline__ int chr_spr_free(int size)
{
    op_spr_free(size);
    return 0;
}

/* Used for the first index only because the bytes ask for it: it makes the loop two instructions longer for the compiler,
 * and that decides which constants move out of the loop. */
static __inline__ u16 chr_index(const u16 *index)
{
    return *index;
}

/* Walks the meshes and their groups of triangles. A group of another kind ends the walk. */
static __inline__ void chr_draw_meshes(ChrSpr *spr, ChrDrawCtx *ctx)
{
    spr->mesh = ctx->payload->meshes;
    for (spr->mesh_cnt = ctx->payload->mesh_cnt; spr->mesh_cnt != 0; spr->mesh_cnt--, spr->mesh++) {
        ChrModel *model;
        u8 *normals;

        CHR_VU0_MUL_MTX(spr, spr->mesh->local_mtx);
        model = spr->mesh->model;
        spr->model = model;
        spr->vtx_base = (u8 *)model + model->vtx_off;
        spr->prim = (ChrPrim *)((u8 *)model + model->prim_off);
        normals = (u8 *)model + model->nrm_off;
        do {
            ChrTri *tri;

            if (spr->prim->type != 0x10) {
                return;
            }
            tri = (ChrTri *)(spr->prim + 1);
            for (spr->tri_cnt = spr->prim->tri_cnt; (s16)spr->tri_cnt > 0; spr->tri_cnt--) {
                ChrVtx *v0, *v1, *v2;
                u8 *limit = spr->buf_end - 0x10;

                if ((u32)(limit - spr->cur) < 0x160) { /* no room for the two packets of a triangle */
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
                CHR_VU0_DRAW_TRI(spr, tri, normals);
                tri++;
            }
            spr->prim = (ChrPrim *)tri;
        } while (spr->prim->type != -1);
    }
}

/* Draws the triangles of a character with height fog through path 3, from two buffers in the scratchpad. */
void EgoChrOvr_draw_mdc(ChrDrawCtx *ctx)
{
    ChrSpr *spr = op_spr_alloc(sizeof(ChrSpr));

    spr->gif_tag = g_chr_ovr_gif_consts[0];
    spr->tex0_reg = 6;
    spr->buf_toggle = 0;
    spr->buf_start = spr->dma_buf[0];
    spr->buf_end = spr->dma_buf[1];
    spr->cur = spr->dma_buf[0];
    spr->fog_tex0 = ctx->tex0;
    spr->fog_reg = 6;
    {
        void *mtx = ctx->matrix, *col = ctx->color, *scl = ctx->scale;

        CHR_VU0_INIT_STATE(spr, ctx, g_chr_ovr_gif_consts - 1, mtx, scl, col, *ctx);
    }
    chr_draw_meshes(spr, ctx);
    if (spr->cur != spr->buf_start) {
        chr_flush(spr);
        while (GIF_CHCR & GIF_CHANNEL_BUSY) {
        }
    }
    chr_spr_free(sizeof(ChrSpr));
}
