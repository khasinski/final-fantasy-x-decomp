/* 09044:4FD0 and 129 relocated copies. The generated ST coordinates are
 * indexed by each face's normal indices. Vertex indices select projected XYZ. */
#include "mesh_work.h"

extern int D_003F3900[];
extern Q *func_002B73D8(Mesh *, Q *, Scratch *);
extern void func_002D1AB8(u8 *, u8 *, u8 *, u8 *, int, u32, u32);

static inline u_long128 generated_st(Q *uv, Q *offset) {
    u_long128 q, high = 4096;
    MMI_OP3("pcpyld", q, high, uv->q);
    MMI_OP3("paddw", q, q, offset->q);
    return q;
}

static inline u_long128 packed_position(u_long128 value, u_long128 xyzMask, u_long128 zBias) {
    MMI_OP3("pand", value, value, xyzMask);
    MMI_OP3("paddw", value, value, zBias);
    return value;
}

void func_01B04FD0(Mesh *mesh, Q *ctx, Vec *matrix, void *unused, Q *texture) {
    Scratch *work = func_002B3888(0x1800);
    Q *args;
    u32 flags;
    u_long128 packed;
    Projected *projected;
    Group *group;
    Vec *positions, *output, *primary, *secondary, *uv;
    unsigned k, n;
    mesh->flags |= 4;
    args = func_002B73D8(mesh, ctx, work);
    VU0_QMTC2(31, rgba(args[1].w[2]));
    packed = 0x3c000000;
    MMI_OP3("pextlw", packed, packed, packed);
    MMI_OP3("pextlw", packed, packed, packed);
    VU0_QMTC2(30, packed);
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_OP("vmul.xyzw $vf31,$vf31,$vf30");
    VU0_SQC2(31, 0x350, work);
    VU0_QMTC2(31, rgba(args[1].w[3]));
    VU0_OP("vitof0.xyzw $vf31,$vf31");
    VU0_SQC2(31, 0x370, work);
    /* This renderer uses the weight buffer for generated UV quadwords. */
    uv = work->layout.lighting + mesh->nnormals;
    work->layout.attributes.generatedUV = uv;
    VU0_OP("vmove.xyzw $vf28,$vf0");
    primary = (Vec *)args[2].w[0];
    VU0_LQC2(24, 0, primary);
    VU0_LQC2(25, 16, primary);
    VU0_LQC2(26, 32, primary);
    VU0_LQC2(27, 48, primary);
    n = (u16)mesh->nvertices;
    positions = (Vec *)args[3].w[2];
    output = (Vec *)work->layout.projected;
    secondary = (Vec *)args[4].w[1];
    if (!secondary) {
        args[4].w[1] = (u32)primary;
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
    VU0_LQC2(27, 0x30, D_004F43A0);
    VU0_LQC2(28, 0x40, D_004F43A0);
    VU0_LQC2(29, 0x50, D_004F43A0);
    while (group->type == 16) {
        int bank = 0, remaining;
        Face *face;
        U64 tex;
        u_long128 xyzMask, zBias;
        U64 keepXY = ~0UL, keepZ = 0xffffffffUL;
        work->layout.faceTag.d[0] = 0x902dc00000008001UL;
        work->layout.faceTag.d[1] = 0x412412412UL;
        work->layout.material[2].d[0] = texture->d[0];
        VU0_QMTC2(31, rgba(group->color));
        VU0_OP("vitof0.xyzw $vf31,$vf31");
        VU0_SQC2(31, 0x2e0, work);
        tex = work->layout.material[2].d[0];
        work->layout.textureOffset.q = 0;
        for (k = 0; k < 2; k++) {
            int dimension = D_003F3900[(tex >> (26 + 4 * k)) & 15];
            int off = args[1].i[k];
            work->layout.textureOffset.i[k] = ((off % (s32)((u32)dimension << 16)) >> 4) / dimension;
        }
        wait_gif();
        start_gif(&work->layout.material[0]);
        remaining = group->count;
        face = (Face *)(group + 1);
        D_006F2E60[1] += remaining;
        flags = work->layout.context[0].w[0];
        work->layout.batchQwords = (work->layout.faceTag.b[7] >> 4) + 2;
        work->layout.batchBytes = work->layout.batchQwords << 4;
        VU0_QMTC2(19, rgba(0x01000000));
        VU0_QMTC2(20, rgba(0xffffffff));
        VU0_OP("vitof0.xyzw $vf19,$vf19");
        VU0_OP("vitof0.xyzw $vf20,$vf20");
        MMI_OP3("pcpyld", xyzMask, keepZ, keepXY);
        zBias = (unsigned)0x4000;
        MMI_OP2("prot3w", zBias, zBias);
        while (remaining) {
            FaceBank *base;
            PacketVertex *out;
            int accepted = 0;
            bank ^= 1;
            base = &work->layout.banks[bank];
            base->giftag.q = work->layout.faceTag.q;
            out = base->vertices;
            do {
                int clip;
                Projected *a = &projected[face->vertex[0]], *b = &projected[face->vertex[1]],
                          *c = &projected[face->vertex[2]];
                VU0_LQC2(15, 0, a);
                VU0_LQC2(16, 0, b);
                VU0_LQC2(17, 0, c);
                if (flags & 16) {
                    Q cross;
                    VU0_OP("vsub.xyzw $vf7,$vf15,$vf16");
                    VU0_OP("vsub.xyzw $vf8,$vf17,$vf16");
                    VU0_OP("vopmula.xyz ACC,$vf7,$vf8");
                    VU0_OP("vopmsub.xyz $vf9,$vf8,$vf7");
                    VU0_OP("vftoi4.z $vf9,$vf9");
                    VU0_QMFC2(cross.q, 9);
                    if (cross.i[2] <= 0)
                        goto next;
                }
                VU0_OP("vsub.xyz $vf1,$vf15,$vf27");
                VU0_OP("vsub.xyz $vf2,$vf16,$vf27");
                VU0_OP("vsub.xyz $vf3,$vf17,$vf27");
                VU0_OP("vnop");
                VU0_OP("vmax.xyz $vf5,$vf1,$vf2");
                VU0_OP("vmax.xyz $vf5,$vf5,$vf3");
                VU0_OP("vmini.xyz $vf6,$vf1,$vf2");
                VU0_OP("vmini.xyz $vf6,$vf6,$vf3");
                VU0_OP("vclipw.xy $vf5,$vf28w");
                VU0_OP("vclipw.xy $vf6,$vf28w");
                VU0_OP("vclipw.xy $vf5,$vf29w");
                VU0_OP("vclipw.xy $vf6,$vf29w");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2(clip, 18);
                VU0_OP("vclipw.z $vf5,$vf27w");
                VU0_OP("vclipw.z $vf6,$vf27w");
                if (clip & 0x28514a)
                    goto next;
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2(clip, 18);
                if (clip & 0x810)
                    goto next;
                VU0_QMTC2(1, rgba(0x80808080));
                VU0_QMTC2(2, rgba(0x80808080));
                VU0_QMTC2(3, rgba(0x80808080));
                VU0_OP("vitof0.xyzw $vf1,$vf1");
                VU0_OP("vitof0.xyzw $vf2,$vf2");
                VU0_OP("vitof0.xyzw $vf3,$vf3");
                VU0_LQC2(9, 0x370, work);
                VU0_LQC2(10, 0x350, work);
                VU0_OP("vmul.xyzw $vf1,$vf1,$vf10");
                VU0_OP("vmul.xyzw $vf2,$vf2,$vf10");
                VU0_OP("vmul.xyzw $vf3,$vf3,$vf10");
                VU0_OP("vadd.xyzw $vf1,$vf1,$vf9");
                VU0_OP("vadd.xyzw $vf2,$vf2,$vf9");
                VU0_OP("vadd.xyzw $vf3,$vf3,$vf9");
                VU0_OP("vmini.xyzw $vf1,$vf1,$vf20");
                VU0_OP("vmini.xyzw $vf2,$vf2,$vf20");
                VU0_OP("vmini.xyzw $vf3,$vf3,$vf20");
                VU0_OP("vmax.xyzw $vf1,$vf1,$vf19");
                VU0_OP("vmax.xyzw $vf2,$vf2,$vf19");
                VU0_OP("vmax.xyzw $vf3,$vf3,$vf19");
                VU0_OP("vftoi0.xyzw $vf1,$vf1");
                VU0_OP("vftoi0.xyzw $vf2,$vf2");
                VU0_OP("vftoi0.xyzw $vf3,$vf3");
                VU0_SQC2(1, 16, out);
                VU0_SQC2(2, 64, out);
                VU0_SQC2(3, 112, out);
                VU0_QMTC2(1, generated_st(((Q *)work->layout.attributes.generatedUV) + face->normal[0], &work->layout.textureOffset));
                VU0_QMTC2(2, generated_st(((Q *)work->layout.attributes.generatedUV) + face->normal[1], &work->layout.textureOffset));
                VU0_QMTC2(3, generated_st(((Q *)work->layout.attributes.generatedUV) + face->normal[2], &work->layout.textureOffset));
                VU0_OP("vitof12.xyz $vf1,$vf1");
                VU0_OP("vitof12.xyz $vf2,$vf2");
                VU0_OP("vitof12.xyz $vf3,$vf3");
                VU0_OP("vmulw.xyz $vf4,$vf1,$vf15w");
                VU0_OP("vmulw.xyz $vf5,$vf2,$vf16w");
                VU0_OP("vmulw.xyz $vf6,$vf3,$vf17w");
                VU0_SQC2(4, 0, out);
                VU0_SQC2(5, 48, out);
                VU0_SQC2(6, 96, out);
                VU0_OP("vftoi4.xyz $vf15,$vf15");
                VU0_OP("vftoi4.xyz $vf16,$vf16");
                VU0_OP("vftoi4.xyz $vf17,$vf17");
                {
                    Q x, y, z;
                    VU0_QMFC2(x.q, 15);
                    VU0_QMFC2(y.q, 16);
                    VU0_QMFC2(z.q, 17);
                    out[0].xyzf.q = packed_position(x.q, xyzMask, zBias);
                    out[1].xyzf.q = packed_position(y.q, xyzMask, zBias);
                    out[2].xyzf.q = packed_position(z.q, xyzMask, zBias);
                }
                out += 3;
                accepted++;
            next:
                remaining--;
                face++;
            } while (remaining > 0 && accepted < 8);
            /* 2B73D8 clears this scratch word for the visible face count. */
            work->layout.batchState.acceptedFaces += accepted;
            if (accepted) {
                int n;
                wait_gif();
                n = base->giftag.b[7] >> 4;
                base->giftag.b[0] = accepted;
                base->dma.q = 0;
                base->dma.b[3] = 0x70;
                base->dma.h[0] = accepted * n + 1;
                start_gif(&base->dma);
            }
        }
        group = (Group *)face;
    }
    D_006F2E60[4] += work->layout.batchState.acceptedFaces;
    wait_gif();
    func_002B39C0(0x1800);
}
