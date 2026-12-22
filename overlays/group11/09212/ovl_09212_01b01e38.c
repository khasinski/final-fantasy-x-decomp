#include "model_trail.h"
#include "vu0.h"
#include "ffx/types.h"

#include "ovl_resident.h"
static __inline__ TrailPoint4 *trailPosition(ModelTrail *trail, int index)
{
    return (TrailPoint4 *)(index * sizeof(TrailPoint4) + (uptr)trail + ((u8 *)&((ModelTrail *)0)->pos - (u8 *)0));
}

extern ShapeDrawParams D_01B012F0;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void *op_shape_draw(void *, ShapeDrawParams *);

void func_01B01E38(ModelTrail *tr, TrailPoint4 *basis, TrailPoint4 *curPos)
{
    TrailPoint4 mat0[4];
    TrailPoint4 mat1[4];
    TrailPoint4 mat2[4];
    TrailPoint4 p0;
    TrailPoint4 diff;
    TrailPoint4 interp;
    ShapeDrawParams *draw;
    int remain;
    TrailPoint4 *m1 = mat1;
    TrailPoint4 *m2 = mat2;
    TrailPoint4 *b = basis;
    int i;
    int idx;
    float acc;
    float segLen;
    TrailFrame *fr;

    effect_copy_screen_camera_mtx(m1, m2);
    fr = &tr->res->frames[tr->frame];
    if (tr->active != 0) {
        tr->timer -= 512;
        if (tr->timer <= 0) {
            tr->frame++;
            if (tr->frame >= tr->res->count) {
                if (fr->flags & 0x80) {
                    tr->frame = 0;
                } else {
                    tr->frame--;
                    tr->active = 0;
                    goto done_anim; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            fr = &tr->res->frames[tr->frame];
            tr->timer = fr->duration;
        }
    }
done_anim:
    {
        TrailPoint4 *dst = trailPosition(tr, tr->head);
        draw = &D_01B012F0;
        draw->matrix = mat0;
        draw->secondMatrix = 0;
        MMI_COPY_VEC_A3(dst, curPos);
    }
    tr->valid[tr->head] = 1;
    idx = tr->head;
    {
        int h = idx + 1;
        tr->head = h;
        if (h >= 128) {
            tr->head = 0;
        }
    }

    remain = 128;
    acc = 0.0f;
    i = 0;
    if (tr->steps > 0) {
        int prev;
        register int neg1 __asm__("$3") = -1;
        int c127 = 127;
        prev = idx - 1;
        if (prev <= neg1) {
            prev = c127;
        }
        if (tr->valid[prev] != 0) {
            while (1) {
                MMI_COPY_VEC_A3(&p0, trailPosition(tr, idx));
                sceVu0SubVector(&diff, &tr->pos[prev], &p0);
                __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                                 "vmul.xyz $vf1, $vf1, $vf1\n"
                                 "vaddy.x  $vf1, $vf1, $vf1\n"
                                 "vaddz.x  $vf1, $vf1, $vf1\n"
                                 "vsqrt    Q, $vf1x\n"
                                 "vwaitq\n"
                                 "vaddq.x  $vf1, $vf0, Q\n"
                                 "qmfc2.ni $7, $vf1\n"
                                 "mtc1     $7, %0"
                                 : "=f"(segLen)
                                 : "r"(&diff)
                                 : "$7", "memory");
                idx--;
                if (idx < 0) {
                    idx = 127;
                }
                if (--remain <= 0) {
                    return;
                }
                if (segLen != 0.0f) {
draw_step:
                    draw->color.channel[0] = (tr->endColor.rgba[0] * i + tr->startColor.rgba[0] * (tr->steps - i)) / tr->steps;
                    draw->color.channel[1] = (tr->endColor.rgba[1] * i + tr->startColor.rgba[1] * (tr->steps - i)) / tr->steps;
                    draw->color.channel[2] = (tr->endColor.rgba[2] * i + tr->startColor.rgba[2] * (tr->steps - i)) / tr->steps;
                    draw->color.channel[3] = (tr->endColor.rgba[3] * i + tr->startColor.rgba[3] * (tr->steps - i)) / tr->steps;

                    if (acc >= segLen) {
                        MMI_COPY_VEC_A3(&interp, &p0);
                    } else {
                        sceVu0ScaleVectorXYZ(&interp, &diff, acc / segLen);
                        sceVu0AddVector(&interp, &p0, &interp);
                        acc += tr->spacing;
                    }
                    i++;

                    {
                        float t = (float)i / (float)tr->steps;
                        float scale = tr->startScale * (1.0f - t) + tr->endScale * t;
                        interp.w = 1.0f;
                        sceVu0UnitMatrix(mat0);
                        sceVu0ScaleVectorXYZ(&mat0[0], &b[0], scale);
                        sceVu0ScaleVectorXYZ(&mat0[1], &b[1], scale);
                        sceVu0ScaleVectorXYZ(&mat0[2], &b[2], scale);
                        sceVu0ApplyMatrix(&mat0[3], m2, &interp);
                        sceVu0MulMatrix(mat0, m1, mat0);
                    }

                    if (draw->color.channel[3] != 0) {
                        draw->packet = op_shape_draw((u8 *)tr->res + fr->shapeOffset, draw);
                    }
                } else {
                    i++;
                }
                {
                    register int cmp __asm__("$2");
                    int steps = tr->steps;
                    __asm__("" : : "r"(cmp));
                    cmp = (i < steps);
                    if (!cmp) {
                        break;
                    }
                    if (!(acc >= segLen)) {
                        goto draw_step; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    prev = idx - 1;
                    if (prev < 0) {
                        prev = 127;
                    }
                    acc -= segLen;
                    if (tr->valid[prev] == 0) {
                        break;
                    }
                }
            }
        }
    }
}
