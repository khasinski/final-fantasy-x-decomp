#include "mesh_work.h"
#include "ffx/types.h"

extern int D_003F3900[];
extern void func_002D10D8(Mesh *, MeshDrawRequest *, Scratch *);
extern void func_002D1AB8(u8 *, u8 *, u8 *, u8 *, int, u32, u32);

void DRAW_LIT_GENERATED_UV(Mesh *mesh, struct P3Req *ctx, ScriptSub *sub, ScriptSub *unused, Q *texture) {
    Scratch *work = func_002B3888(0x1800);
    MeshDrawRequest *args;
    u32 flags;
    u_long128 packed;
#ifdef MESH_COMPACT_PROJECTION
    Vec *projected;
#else
    Projected *projected;
#endif
    Group *group;
    Vec *lighting;
    u32 env;
    unsigned k;
    mesh->flags |= 4;
    args = func_002B73D8(mesh, ctx, work);
    VU0_QMTC2(31, rgba(args->fields.colorScale));
    packed = 0x3c000000;
    MMI_OP3("pextlw", packed, packed, packed);
    MMI_OP3("pextlw", packed, packed, packed);
    VU0_QMTC2(30, packed);
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_OP("vmul.xyzw $vf31,$vf31,$vf30");
    VU0_SQC2(31, 0x350, work);
    env = func_002B7320();
    VU0_QMTC2(31, rgba(args->fields.tint));
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_QMTC2(30, rgba(env));
    VU0_OP("vitof0.xyzw $vf30,$vf30");
    flags = args->fields.ambientMix;
    MMI_OP3("pextlw", packed, flags, flags);
    MMI_OP3("pextlw", packed, packed, packed);
    VU0_QMTC2(29, packed);
    VU0_QMTC2(28, 0x3c000000);
    VU0_OP("vitof0.xyzw $vf29,$vf29");
    VU0_OP("vmulx.xyzw $vf29,$vf29,$vf28x");
    VU0_OP("vsub.w $vf29,$vf0,$vf29");
    VU0_OP("vmulw.xyzw $vf31,$vf31,$vf29w");
    VU0_OP("vmulx.xyzw $vf30,$vf30,$vf29x");
    VU0_OP("vadd.xyzw $vf31,$vf31,$vf30");
    VU0_SQC2(31, 0x370, work);
#ifdef MESH_COMPACT_PROJECTION
    /* 2B73D8 has already placed the normals after the 16-byte projections. */
    work->layout.attributes.generatedUV = work->layout.lighting + mesh->nnormals;
#else
    projected = args->fields.projected;
    lighting = (Vec *)(projected + mesh->nvertices);
    work->layout.projected = projected;
    work->layout.lighting = lighting;
    work->layout.attributes.generatedUV = lighting + mesh->nnormals;
#endif
    func_002D10D8(mesh, args, work);
    func_002D1AB8((u8 *)mesh, (u8 *)args, (u8 *)work, (u8 *)work->layout.attributes.generatedUV, (int)(sub->f3C * 16.0f), texture->b[10] << 4,
                  texture->b[11] << 4);
    group = (Group *)((u8 *)mesh + mesh->groups);
    projected = (void *)work->layout.projected;
    lighting = work->layout.lighting;
#define MESH_NORMAL_LIGHTING
#include "emit_generated_uv.inc.c"
    wait_gif();
    func_002B39C0(0x1800);
}
