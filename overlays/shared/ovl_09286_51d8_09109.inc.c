static __inline__ void copyVec128_09286(void *dst, const void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

/* One function shared by containers 09109, 09286, 09437: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(AnimatedTrail *tr, P9Vec *basis, P9Vec *curPos)
{
    P9Vec mat0[4];
    P9Vec mat1[4];
    P9Vec mat2[4];
    P9Vec p0;
    P9Vec diff;
    P9Vec interp;
    ShapeDrawParams *draw;
    int remain;
    P9Vec *m1 = mat1;
    P9Vec *m2 = mat2;
    int i;
    int idx;
    float acc;
    float segLen;
    ShapeFrame *fr;

    fn_ovl_2960(m1, m2);
    fr = ShapePlayerTick(&tr->animation);
    {
        int h = tr->head + 1;
        draw = &g_ovl_draw;
        draw->matrix = mat0;
        draw->secondMatrix = 0;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }
    {
        P9Vec *dst = ShapeTrailSample(tr, tr->head);
        copyVec128_09286(dst, curPos);
    }

    remain = 32;
    acc = 0.0f;
    segLen = 0.0f;
    idx = tr->head;
    for (i = 0; i < tr->steps; i++) {
        if (acc >= segLen) {
            int prev = idx - 1;
            if (prev < 0) {
                prev = 31;
            }
            acc -= segLen;
            copyVec128_09286(&p0, ShapeTrailSample(tr, idx));
            func_002DD038(&diff, &tr->position[prev], &p0);
            __asm__ volatile("lqc2     $vf1, 0(%1)\n\t"
                             "vmul.xyz $vf1, $vf1, $vf1\n\t"
                             "vaddy.x  $vf1, $vf1, $vf1\n\t"
                             "vaddz.x  $vf1, $vf1, $vf1\n\t"
                             "vsqrt    Q, $vf1x\n\t"
                             "vwaitq\n\t"
                             "vaddq.x  $vf1, $vf0, Q\n\t"
                             "qmfc2    $7, $vf1\n\t"
                             "mtc1     $7, %0"
                             : "=f"(segLen)
                             : "r"(&diff)
                             : "$7", "memory");
            idx--;
            if (idx < 0) {
                idx = 31;
            }
            if (--remain <= 0) {
                break;
            }
            if (segLen == 0.0f) {
                continue;
            }
        }

        draw->color.channel[0] = (tr->endColor.rgba[0] * i + tr->startColor.rgba[0] * (tr->steps - i)) / tr->steps;
        draw->color.channel[1] = (tr->endColor.rgba[1] * i + tr->startColor.rgba[1] * (tr->steps - i)) / tr->steps;
        draw->color.channel[2] = (tr->endColor.rgba[2] * i + tr->startColor.rgba[2] * (tr->steps - i)) / tr->steps;
        draw->color.channel[3] = (tr->endColor.rgba[3] * i + tr->startColor.rgba[3] * (tr->steps - i)) / tr->steps;

        if (acc >= segLen) {
            copyVec128_09286(&interp, &p0);
        } else {
            func_002DD998(&interp, &diff, acc / segLen);
            func_002DD020(&interp, &p0, &interp);
            acc += tr->spacing;
        }

        {
            float t = (float)(i + 1) / (float)tr->steps;
            float scale = tr->startScale * (1.0f - t) + tr->endScale * t;
            interp.w = 1.0f;
            func_002DD128(mat0);
            func_002DD998(&mat0[0], &basis[0], scale);
            func_002DD998(&mat0[1], &basis[1], scale);
            func_002DD998(&mat0[2], &basis[2], scale);
            func_002DCE08(&mat0[3], m2, &interp);
            func_002DCE38(mat0, m1, mat0);
        }

        if (draw->color.channel[3] != 0) {
            draw->packet = func_002CD590((u8 *)tr->animation.data + fr->offset, draw);
        }
    }
}
