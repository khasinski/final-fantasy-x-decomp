/* Shared type-16 lit triangle stream for 3078 and 5F98. */
        wait_gif();
        start_gif(&work->layout.material[0]);
        remaining = group->count;
        face = (Face *)(group + 1);
        D_006F2E60[1] += remaining;
        flags = work->layout.request.fields.flags;
        work->layout.batchQwords = (work->layout.faceTag.b[7] >> 4) + 2;
        work->layout.batchBytes = work->layout.batchQwords << 4;
        VU0_QMTC2(19, rgba(0));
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
                int clip;
#ifdef MESH_COMPACT_PROJECTION
                Vec *a = &projected[face->vertex[0]], *b = &projected[face->vertex[1]],
                    *c = &projected[face->vertex[2]];
#else
                Projected *a = &projected[face->vertex[0]], *b = &projected[face->vertex[1]],
                          *c = &projected[face->vertex[2]];
#endif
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
                weights = work->layout.attributes.weights;
                VU0_LQC2(6, 0, weights[face->vertex[0]]);
                VU0_LQC2(7, 0, weights[face->vertex[1]]);
                VU0_LQC2(8, 0, weights[face->vertex[2]]);
                VU0_LQC2(22, 0, lighting[face->normal[0]]);
                VU0_LQC2(23, 0, lighting[face->normal[1]]);
                VU0_LQC2(24, 0, lighting[face->normal[2]]);
#ifdef MESH_COMPACT_PROJECTION
                VU0_QMTC2(1, rgba(0x80808080));
                VU0_QMTC2(2, rgba(0x80808080));
                VU0_QMTC2(3, rgba(0x80808080));
                VU0_OP("vitof0.xyzw $vf1,$vf1");
                VU0_OP("vitof0.xyzw $vf2,$vf2");
                VU0_OP("vitof0.xyzw $vf3,$vf3");
#else
                VU0_LQC2(1, 0x2e0, work);
                VU0_LQC2(2, 0x2e0, work);
                VU0_LQC2(3, 0x2e0, work);
#endif
                VU0_LQC2(9, 0x370, work);
                VU0_LQC2(10, 0x350, work);
                VU0_OP("vmul.xyz $vf1,$vf1,$vf22");
                VU0_OP("vmul.xyz $vf2,$vf2,$vf23");
                VU0_OP("vmul.xyz $vf3,$vf3,$vf24");
                VU0_OP("vmul.xyzw $vf1,$vf1,$vf10");
                VU0_OP("vmul.xyzw $vf2,$vf2,$vf10");
                VU0_OP("vmul.xyzw $vf3,$vf3,$vf10");
                VU0_OP("vadd.xyzw $vf1,$vf1,$vf9");
                VU0_OP("vadd.xyzw $vf2,$vf2,$vf9");
                VU0_OP("vadd.xyzw $vf3,$vf3,$vf9");
                VU0_OP("vmulx.xyzw $vf1,$vf1,$vf6x");
                VU0_OP("vmulx.xyzw $vf2,$vf2,$vf7x");
                VU0_OP("vmulx.xyzw $vf3,$vf3,$vf8x");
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
#ifdef MESH_COMPACT_PROJECTION
                VU0_OP("vftoi4.xyz $vf15,$vf15");
                VU0_OP("vftoi4.xyz $vf16,$vf16");
                VU0_OP("vftoi4.xyz $vf17,$vf17");
                {
                    Q x, y, z;
                    u_long128 xyzMask;
                    U64 keepXY = ~0UL, keepZ = 0xffffffffUL;
                    MMI_OP3("pcpyld", xyzMask, keepZ, keepXY);
                    VU0_QMFC2(x.q, 15);
                    VU0_QMFC2(y.q, 16);
                    VU0_QMFC2(z.q, 17);
                    MMI_OP3("pand", x.q, x.q, xyzMask);
                    MMI_OP3("pand", y.q, y.q, xyzMask);
                    MMI_OP3("pand", z.q, z.q, xyzMask);
                    out[0].xyzf.q = x.q;
                    out[1].xyzf.q = y.q;
                    out[2].xyzf.q = z.q;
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
