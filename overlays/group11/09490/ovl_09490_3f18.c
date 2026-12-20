#include "trail_draw.h"
#include "trail_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void func_01B06120(void *, void *);

void func_01B03F18(SeededTrail *tr, P9Vec *basis, float *curPos) {
    P9Vec mat0[4];
    P9Vec mat1[4];
    P9Vec mat2[4];
    P9Vec mat3[4];
    P9Vec p0;
    P9Vec diff;
    P9Vec interp;
    ShapeDrawParams *draw;
    int remain;
    P9Vec *m1 = mat1;
    P9Vec *m2 = mat2;
    int i;
    int idx;
    int seed;
    ShapeAnimation *data;
    ShapeFrame *frame;
    float segLen;
    float acc;

    func_01B06120(m1, m2);
    draw = &D_01B00F20;
    draw->matrix = mat0;
    draw->secondMatrix = mat3;

    {
        P9Vec *dst = ShapeTrailSample(tr, tr->head);
        MMI_COPY_VEC_A3(dst, curPos);
    }
    tr->valid[tr->head] = 1;
    idx = tr->head;
    if (func_00116068() != 0) {
        int h = tr->head + 1;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }

    remain = 32;
    segLen = 0.0f;
    seed = tr->seed;
    acc = segLen;
    /* The pause checks can change playback state. Capture the old frame first. */
    data = tr->animation.data;
    frame = ShapePlayerFrame(data, tr->animation.frame);
    if ((func_00116068() != 0 || tr->animation.frame > 0) && func_00116068() != 0) {
        if (tr->animation.playing && (tr->animation.timer -= 0x200) <= 0) {
            if (++tr->animation.frame >= data->packetCount) {
                if (frame->flags & 0x80) {
                    tr->animation.frame = 0;
                } else {
                    tr->animation.frame--;
                    tr->animation.playing = 0;
                    goto done_anim; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            frame = ShapePlayerFrame(data, tr->animation.frame);
            tr->animation.timer = frame->duration;
        }
    }
done_anim:
    for (i = 0; i < tr->steps; i++) {
        if (acc >= segLen) {
            int prev = idx - 1;
            if (prev < 0) {
                prev = 31;
            }
            acc -= segLen;
            if (tr->valid[prev] != 1) {
                break;
            }
            MMI_COPY_VEC_A3(&p0, ShapeTrailSample(tr, idx));
            func_002DD038(&diff, &tr->position[prev], &p0);
            __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                             "vmul.xyz $vf1, $vf1, $vf1\n"
                             "vaddy.x  $vf1, $vf1, $vf1\n"
                             "vaddz.x  $vf1, $vf1, $vf1\n"
                             "vsqrt    Q, $vf1x\n"
                             "vwaitq\n"
                             "vaddq.x  $vf1, $vf0, Q\n"
                             "qmfc2    $7, $vf1\n"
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

        seed = (seed * 0x80D + 7) & 0xFFFF;
        draw->color.channel[0] = (tr->endColor.rgba[0] * i + tr->startColor.rgba[0] * (tr->steps - i)) / tr->steps;
        draw->color.channel[1] = (tr->endColor.rgba[1] * i + tr->startColor.rgba[1] * (tr->steps - i)) / tr->steps;
        draw->color.channel[2] = (tr->endColor.rgba[2] * i + tr->startColor.rgba[2] * (tr->steps - i)) / tr->steps;
        draw->color.channel[3] = (tr->endColor.rgba[3] * i + tr->startColor.rgba[3] * (tr->steps - i)) / tr->steps;

        if (acc >= segLen) {
            MMI_COPY_VEC_A3(&interp, &p0);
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
            func_002DD1C8(mat0, mat0, ((float)(seed - 0x7FFF) * (1.0f / 32768.0f)) * 3.1415927f);
            func_002DCE08(&mat0[3], m2, &interp);
            func_002DD0C0(mat3, mat0);
            mat3[3].z += -3.0f;
            func_002DCE38(mat3, m1, mat3);
            func_002DCE38(mat0, m1, mat0);
        }

        if (draw->color.channel[3] != 0) {
            draw->packet = func_002CD590(SeededTrailImage(tr, seed), draw);
        }
    }
}
