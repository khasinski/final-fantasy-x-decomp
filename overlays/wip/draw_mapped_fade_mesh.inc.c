/* 09044:7518 and 09065:7938 use fogged vertices. 09335:73A8 uses XYZ/W only. */
#include "09044/mesh_work.h"
#include "../p3_overlay.h"

#ifdef MAPPED_COMPACT_XYZ
typedef Vec MappedProjected;
#define MAPPED_TEXTURED_TAG 0x902dc00000008001UL
#define MAPPED_UNTEXTURED_TAG 0x9025c00000008001UL
#else
typedef Projected MappedProjected;
#define MAPPED_TEXTURED_TAG 0x903dc00000008001UL
#define MAPPED_UNTEXTURED_TAG 0x9035c00000008001UL
#endif

extern int D_003F3900[];
extern void func_002D10D8(Mesh *, MeshDrawRequest *, Scratch *);

static inline int emit_mapped_triangle(Scratch *work, Face *face, MappedProjected *projected, Vec *lighting,
                            PacketVertex *out, u32 flags, int useSlotAlpha)
{
    int clip;
    MappedProjected *a, *b, *c;
    a = projected + face->vertex[0];
    b = projected + face->vertex[1];
    c = projected + face->vertex[2];
    VU0_LQC2(15, 0, a);
    VU0_LQC2(16, 0, b);
    VU0_LQC2(17, 0, c);
    /* Assigned fade slots bypass backface rejection. Both paths clip. */
    if (!useSlotAlpha && (flags & 16)) {
        Q cross;
        VU0_OP("vsub.xyzw $vf7,$vf15,$vf16");
        VU0_OP("vsub.xyzw $vf8,$vf17,$vf16");
        VU0_OP("vopmula.xyz ACC,$vf7,$vf8");
        VU0_OP("vopmsub.xyz $vf9,$vf8,$vf7");
        VU0_OP("vftoi4.z $vf9,$vf9");
        VU0_QMFC2(cross.q, 9);
        if (cross.i[2] <= 0)
            return 0;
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
        return 0;
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2(clip, 18);
    if (clip & 0x810)
        return 0;
    VU0_LQC2(22, 0, lighting[face->normal[0]]);
    VU0_LQC2(23, 0, lighting[face->normal[1]]);
    VU0_LQC2(24, 0, lighting[face->normal[2]]);
    VU0_LQC2(1, 0x2e0, work);
    VU0_LQC2(2, 0x2e0, work);
    VU0_LQC2(3, 0x2e0, work);
    if (useSlotAlpha) {
        VU0_LQC2(10, 0x350, work);
        VU0_QMTC2(9, (u16)work->mapped.current->alpha);
        VU0_OP("vitof12.xyzw $vf9,$vf9");
        VU0_OP("vmr32.xyzw $vf9,$vf9");
        VU0_OP("vmove.w $vf10,$vf9");
        VU0_LQC2(9, 0x370, work);
    } else {
        VU0_LQC2(9, 0x370, work);
        VU0_LQC2(10, 0x350, work);
    }
    VU0_OP("vmul.xyz $vf1,$vf1,$vf22");
    VU0_OP("vmul.xyz $vf2,$vf2,$vf23");
    VU0_OP("vmul.xyz $vf3,$vf3,$vf24");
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
    VU0_QMTC2(1, mesh_packed_signed_st(face->uv[0], &work->layout.textureOffset));
    VU0_QMTC2(2, mesh_packed_signed_st(face->uv[1], &work->layout.textureOffset));
    VU0_QMTC2(3, mesh_packed_signed_st(face->uv[2], &work->layout.textureOffset));
    VU0_OP("vitof12.xyz $vf1,$vf1");
    VU0_OP("vitof12.xyz $vf2,$vf2");
    VU0_OP("vitof12.xyz $vf3,$vf3");
    VU0_OP("vmulw.xyz $vf4,$vf1,$vf15w");
    VU0_OP("vmulw.xyz $vf5,$vf2,$vf16w");
    VU0_OP("vmulw.xyz $vf6,$vf3,$vf17w");
    VU0_SQC2(4, 0, out);
    VU0_SQC2(5, 48, out);
    VU0_SQC2(6, 96, out);
#ifdef MAPPED_COMPACT_XYZ
    {
        u_long128 x, y, z, mask;
        MMI_OP3("pcpyld", mask, 0xffffffffUL, ~0UL);
        VU0_OP("vftoi4.xyz $vf15,$vf15");
        VU0_OP("vftoi4.xyz $vf16,$vf16");
        VU0_OP("vftoi4.xyz $vf17,$vf17");
        VU0_QMFC2(x, 15);
        VU0_QMFC2(y, 16);
        VU0_QMFC2(z, 17);
        MMI_OP3("pand", out[0].xyzf.q, x, mask);
        MMI_OP3("pand", out[1].xyzf.q, y, mask);
        MMI_OP3("pand", out[2].xyzf.q, z, mask);
    }
#else
    VU0_OP("vftoi4.xyzw $vf15,$vf15");
    VU0_OP("vftoi4.xyzw $vf16,$vf16");
    VU0_OP("vftoi4.xyzw $vf17,$vf17");
    VU0_SQC2(15, 32, out);
    VU0_SQC2(16, 80, out);
    VU0_SQC2(17, 128, out);
    out[0].xyzf.w[3] = a->fog;
    out[1].xyzf.w[3] = b->fog;
    out[2].xyzf.w[3] = c->fog;
#endif
    return 1;
}

int DRAW_MAPPED_FACES(Mesh *mesh, struct P3Req *context, ScriptSub *script, ScriptSub *otherScript,
                      P3FadePool *pool, int cursor)
{
    Scratch *work = func_002B3888(0x1800);
    MeshDrawRequest *args = func_002B73D8(mesh, context, work);
    u32 env, flags;
    u_long128 packed;
    MappedProjected *projected;
    Vec *lighting, *weights;
    Group *group;
    int k;
    work->layout.batchState.untexturedTag.q = 0;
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
    projected = (MappedProjected *)args->fields.projected;
    lighting = (Vec *)(projected + mesh->nvertices);
    weights = lighting + mesh->nnormals;
    work->layout.projected = (Projected *)projected;
    work->layout.lighting = lighting;
    work->layout.attributes.weights = weights;
    func_002D10D8(mesh, args, work);
    /* 7110 assigns fade slots to source triangles; 7490 marks expired slots -2. */
    work->mapped.faceMap = pool->map;
    work->mapped.cursor.index = cursor;
    work->mapped.entries = (P3FadeEnt *)((u8 *)pool + offsetof(P3FadePool, ent));
    projected = (MappedProjected *)work->layout.projected;
    lighting = work->layout.lighting;
    group = (Group *)((u8 *)mesh + mesh->groups);
    VU0_LQC2(27, 0x30, D_004F43A0);
    VU0_LQC2(28, 0x40, D_004F43A0);
    VU0_LQC2(29, 0x50, D_004F43A0);
    while (group->type == 16) {
        int bank = 0, remaining;
        Face *face;
        U64 tex;
        work->layout.faceTag.d[0] = MAPPED_TEXTURED_TAG;
        work->layout.batchState.untexturedTag.d[0] = MAPPED_UNTEXTURED_TAG;
        work->layout.faceTag.d[1] = work->layout.batchState.untexturedTag.d[1] = 0x412412412UL;
        VU0_QMTC2(31, rgba(group->color));
        VU0_OP("vitof0.xyzw $vf31,$vf31");
        VU0_SQC2(31, 0x2e0, work);
        work->layout.material[2].w[0] = group->tex0lo + args->fields.textureBase;
        work->layout.material[2].w[1] = group->tex0hi + ((u32)args->fields.textureBufferWidth << 5);
        tex = work->layout.material[2].d[0];
        work->layout.textureOffset.q = 0;
        for (k = 0; k < 2; k++) {
            int dimension = D_003F3900[(tex >> (26 + 4 * k)) & 15];
            int off = args->fields.textureOffset[k];
            work->layout.textureOffset.i[k] = ((off % (s32)((u32)dimension << 16)) >> 4) / dimension;
        }
        wait_gif();
        start_gif(&work->layout.material[0]);
        remaining = group->count;
        face = (Face *)(group + 1);
        D_006F2E60[1] += remaining;
        flags = work->layout.request.fields.flags;
        work->layout.batchQwords = (work->layout.faceTag.b[7] >> 4) + 2;
        work->layout.batchBytes = work->layout.batchQwords << 4;
        VU0_QMTC2(19, rgba(0x01000000));
        VU0_QMTC2(20, rgba(0xffffffff));
        VU0_OP("vitof0.xyzw $vf19,$vf19");
        VU0_OP("vitof0.xyzw $vf20,$vf20");
        while (remaining) {
            FaceBank *base;
            PacketVertex *out;
            int accepted = 0;
            bank ^= 1;
            base = &work->layout.banks[bank];
            base->giftag.q = work->layout.faceTag.q;
            out = base->vertices;
            do {
                int mapIndex = work->mapped.cursor.index;
                int slot = work->mapped.faceMap[mapIndex];
                /* Retail advances only the low halfword, including for culled faces. */
                work->mapped.cursor.half[0] = (u16)((u32)mapIndex + 1);
                if (slot < 0) {
                    if (slot == -2 || !emit_mapped_triangle(work, face, projected, lighting, out, flags, 0))
                        goto next;
                } else {
                    work->mapped.current = work->mapped.entries + slot;
                    if (!emit_mapped_triangle(work, face, projected, lighting, out, flags, 1))
                        goto next;
                }
                out += 3;
                accepted++;
            next:
                remaining--;
                face++;
            } while (remaining > 0 && accepted < 8);
            if (accepted) {
                int registersPerTriangle;
                wait_gif();
                /* One PACKED loop emits the three vertices of a triangle.
                 * Each vertex contributes ST, RGBAQ and XYZF2. */
                registersPerTriangle = base->giftag.b[7] >> 4;
                base->giftag.b[0] = accepted;
                base->dma.q = 0;
                base->dma.b[3] = 0x70;
                base->dma.h[0] = accepted * registersPerTriangle + 1;
                start_gif(&base->dma);
            }
        }
        group = (Group *)face;
    }
    wait_gif();
    func_002B39C0(0x1800);
    return work->mapped.cursor.index;
}
