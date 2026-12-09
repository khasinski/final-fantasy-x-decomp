/* 09044:4FD0 and 129 relocated copies. The generated ST coordinates are
 * indexed by each face's normal indices. Vertex indices select projected XYZ. */
#include "mesh_work.h"

extern int D_003F3900[];
extern void func_002D1AB8(u8 *, u8 *, u8 *, u8 *, int, u32, u32);

void func_01B04FD0(Mesh *mesh, struct P3Req *ctx, Vec *matrix, void *unused, Q *texture) {
    Scratch *work = func_002B3888(0x1800);
    MeshDrawRequest *args;
    u32 flags;
    u_long128 packed;
    Projected *projected;
    Group *group;
    Vec *positions, *output, *primary, *secondary, *uv;
    unsigned k, n;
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
    VU0_QMTC2(31, rgba(args->fields.tint));
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_SQC2(31, 0x370, work);
    /* This renderer uses the weight buffer for generated UV quadwords. */
    uv = work->layout.lighting + mesh->nnormals;
    work->layout.attributes.generatedUV = uv;
    VU0_OP("vmove.xyzw $vf28,$vf0");
    primary = args->fields.projection;
    VU0_LQC2(24, 0, primary);
    VU0_LQC2(25, 16, primary);
    VU0_LQC2(26, 32, primary);
    VU0_LQC2(27, 48, primary);
    n = (u16)mesh->nvertices;
    positions = args->fields.positions;
    output = (Vec *)work->layout.projected;
    secondary = args->fields.depthMatrix;
    if (!secondary) {
        args->fields.depthMatrix = primary;
        VU0_LQC2(28, 0, positions);
        for (k = 0; k < n; k++, output++, positions++) {
            int status;
            VU0_OP("vmove.w $vf28,$vf0");
            MESH_TRANSFORM_POINT(24, 25, 26, 27, 31);
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vdiv Q,$vf0w,$vf31w");
            VU0_CFC2(status, 17);
            VU0_SQC2(0, 0, output);
            VU0_OP("vwaitq");
            if (!(status & 17)) {
                VU0_OP("vmulq.xyz $vf29,$vf31,Q");
                VU0_OP("vmulq.w $vf29,$vf0,Q");
                VU0_SQC2(29, 0, output);
            }
            if (k + 1 < n) {
                VU0_LQC2(28, 16, positions);
            }
        }
    } else {
        VU0_LQC2(20, 0, secondary);
        VU0_LQC2(21, 16, secondary);
        VU0_LQC2(22, 32, secondary);
        VU0_LQC2(23, 48, secondary);
        VU0_LQC2(28, 0, positions);
        for (k = 0; k < n; k++, output++, positions++) {
            int status;
            VU0_OP("vmove.w $vf28,$vf0");
            MESH_TRANSFORM_POINT(24, 25, 26, 27, 31);
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vdiv Q,$vf0w,$vf31w");
            VU0_CFC2(status, 17);
            VU0_SQC2(0, 0, output);
            VU0_OP("vmulax.xyzw ACC,$vf20,$vf28x");
            if (!(status & 17)) {
                VU0_OP("vmadday.xyzw ACC,$vf21,$vf28y");
                VU0_OP("vmaddaz.xyzw ACC,$vf22,$vf28z");
                VU0_OP("vmaddw.xyzw $vf30,$vf23,$vf28w");
                VU0_OP("vwaitq");
                VU0_OP("vmulq.xyz $vf29,$vf31,Q");
                VU0_OP("vmulq.w $vf29,$vf0,Q");
                VU0_OP("vdiv Q,$vf0w,$vf30w");
                VU0_OP("vwaitq");
                VU0_OP("vmulq.z $vf29,$vf30,Q");
                VU0_SQC2(29, 0, output);
            }
            if (k + 1 < n) {
                VU0_LQC2(28, 16, positions);
            }
        }
    }
    func_002D1AB8((u8 *)mesh, (u8 *)args, (u8 *)work, (u8 *)uv, (int)(matrix[3][3] * 16.0f), texture->b[10] << 4,
                  texture->b[11] << 4);
    group = (Group *)((u8 *)mesh + mesh->groups);
    projected = work->layout.projected;
#include "emit_generated_uv.inc.c"
    wait_gif();
    func_002B39C0(0x1800);
}
