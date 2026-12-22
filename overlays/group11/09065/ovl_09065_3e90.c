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

typedef struct {
    s32 w00;        /* 0x00 */
    s32 w04;        /* 0x04 */
    u8 pad08[0x14];
    s32 w1C;        /* 0x1C */
    u8 pad20[0x2C];
    s8 b4C;         /* 0x4C */
    s8 b4D;         /* 0x4D */
    s16 pad4E;
    s16 h50;        /* 0x50 */
    s16 h52;        /* 0x52 */
    s16 h54;        /* 0x54 */
    s16 h56;        /* 0x56 */
} Ovl3E90Ctx;

extern void *func_01B04048(const P2Wave *, const P2Ring *, const P2Texture *, P2Mesh *, const Vec4 *, const Vec4 *, const Vec4 *);
extern void func_002B5830(void *dst, void *src);
extern void func_002B56D8(void *dst, void *a, void *b);
extern u8 *func_002B7B20(P2Mesh *mesh, Ovl3E90Ctx *ctx);

void func_01B03E90(Ovl3E90Obj *a0, P2Wave *wave, const P2Ring *ring, const P2Texture *texture, const s16 *lights,
                   Vec4 *a5, Vec4 *a6, Vec4 *a7)
{
    ScriptThread *thread;
    P2Mesh *mesh;
    OpMdDrawReq *ctx;

    thread = op_spr_alloc(0x400);
    mesh = a0->mesh;
    func_01B04048(wave, ring, texture, mesh, a5, a6, a7);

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

    func_002B5830(thread->m80, a5);
    func_002B56D8(thread->mC0, a6, thread->m80);
    func_002B56D8(thread->mC0, a7, thread->mC0);
    func_002B7B20(mesh, ctx);
    op_spr_free(0x400);
}
