/* EE Battle-Effect Overlay: group 0x11, file 09065 (shared by 131 p4/p2 overlays)
 * .text: 0x01B03E90..0x01B04048 (1 function, 440B).
 */
#include "shared/draw/mesh/ring_mesh.h"
#include "ffx/model_draw.h"

#include "shared/battle/resident_api.h"

extern void *opus_ring_wave_mesh_build(const P2Wave *, const P2Ring *, const P2Texture *, P2Mesh *, const Vec4 *, const Vec4 *, const Vec4 *);
extern void op_m_copy(void *dst, void *src);

void opus_ring_wave_draw(OpusPool *pool, P2Wave *wave, const P2Ring *ring, const P2Texture *texture, const s16 *lights,
                   Vec4 *model, Vec4 *local, Vec4 *screen)
{
    ScriptThread *thread;
    P2Mesh *mesh;
    OpMdDrawReq *ctx;
    float lightLevel;

    thread = op_spr_alloc(0x400);
    mesh = pool->slots.workBuffer;
    opus_ring_wave_mesh_build(wave, ring, texture, mesh, model, local, screen);

    ctx = &thread->scratch.draw;
    opps_md_init_notc(ctx, thread, pool, (ScriptSub *)wave, -1);

    ctx->flags = 0x44C;
    ctx->specular = 0;
    ctx->workBuffer = (void *)0x01F80000;
    opps_md_point4_init(ctx, thread, pool, (ScriptSub *)wave, lights);

    ctx->baseLevel = (s32)(wave->params[0].lane3.w * 0.5f);
    lightLevel = wave->params[1].lane3.w;
    ctx->left = 1;
    ctx->right = 0x1FF;
    ctx->top = 1;
    ctx->bottom = 0x19F;
    ctx->lightLevel = (s32)(lightLevel * 0.5f);

    if ((texture->words[0] & 0x3FFF) >= 0x3400) {
        mesh->flags = (mesh->flags & ~0x10) | 4;
    } else {
        mesh->flags = (mesh->flags | 0x10) & ~4;
    }

    op_m_copy(thread->modelMatrix, model);
    op_mul_m(thread->drawMatrix, local, thread->modelMatrix);
    op_mul_m(thread->drawMatrix, screen, thread->drawMatrix);
    op1_md_draw((OmdH *)mesh, ctx);
    op_spr_free(0x400);
}
