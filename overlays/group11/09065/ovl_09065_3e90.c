/* EE Battle-Effect Overlay: group 0x11, file 09065 (shared by 131 p4/p2 overlays)
 * .text: 0x01B03E90..0x01B04048 (1 function, 440B).
 */
#include "../../ring_mesh.h"
#include "ffx/model_draw.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x28];
    P2Mesh *mesh;   /* 0x28 */
} Ovl3E90Obj;

extern void *opus_ring_wave_mesh_build(const P2Wave *, const P2Ring *, const P2Texture *, P2Mesh *, const Vec4 *, const Vec4 *, const Vec4 *);
extern void op_m_copy(void *dst, void *src);

void opus_ring_wave_draw(Ovl3E90Obj *a0, P2Wave *wave, const P2Ring *ring, const P2Texture *texture, const s16 *lights,
                   Vec4 *a5, Vec4 *a6, Vec4 *a7)
{
    ScriptThread *thread;
    P2Mesh *mesh;
    OpMdDrawReq *ctx;

    thread = op_spr_alloc(0x400);
    mesh = a0->mesh;
    opus_ring_wave_mesh_build(wave, ring, texture, mesh, a5, a6, a7);

    ctx = &thread->scratch.draw;
    opps_md_init_notc(ctx, thread, (OpusPool *)a0, (ScriptSub *)wave, -1);

    ctx->flags = 0x44C;
    ctx->specular = 0;
    ctx->workBuffer = (void *)0x01F80000;
    opps_md_point4_init(ctx, thread, (OpusPool *)a0, (ScriptSub *)wave, lights);

    {
        /* DEBT(ORDER): Read the light level between the base level and ordered scissor stores. */
        float lightLevel;
        ctx->baseLevel = (int)(wave->params[0].w * 0.5f);
        lightLevel = (*(volatile float *)&wave->params[1].w) * 0.5f;
        *(volatile s16 *)&ctx->right = 0x1FF;
        *(volatile s16 *)&ctx->top = 1;
        *(volatile s16 *)&ctx->bottom = 0x19F;
        *(volatile s16 *)&ctx->left = 1;
        ctx->lightLevel = (u8)(int)lightLevel;
    }

    if ((texture->words[0] & 0x3FFF) >= 0x3400) {
        mesh->flags = (mesh->flags & ~0x10) | 4;
    } else {
        mesh->flags = (mesh->flags | 0x10) & ~4;
    }

    op_m_copy(thread->modelMatrix, a5);
    op_mul_m(thread->drawMatrix, a6, thread->modelMatrix);
    op_mul_m(thread->drawMatrix, a7, thread->drawMatrix);
    op1_md_draw((OmdH *)mesh, ctx);
    op_spr_free(0x400);
}
