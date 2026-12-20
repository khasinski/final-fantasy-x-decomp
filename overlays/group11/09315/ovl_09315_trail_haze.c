#include "seeded_trail.h"
#include "vu0.h"
#include "ffx/types.h"

#include "ovl_resident.h"
extern ShapeDrawParams D_01B00730;

extern void func_01B033E0(void *, void *);
extern void *func_002CD590(void *, ShapeDrawParams *);

typedef struct {
    P9Vec pos;
    P9Vec color;
    void *table;
    u8 *packet;
    void *matrix;
    s32 depth;
    union {
        P9Vec vector;
        struct { float xyz[3]; s32 flags; } draw;
    } size;
    unsigned long tex0, scissor, xyoffset;
    float width, height;
} Haze;
extern unsigned long D_006F2CE0[];
extern void *Sg_GetDBuffDC(s32 *);
extern void func_002830A0(Haze *);
extern int func_002832F0(Haze *);
extern void func_002B2AD8(void *, u32, s32, int);

void func_01B01318(SeededTrail *tr, P9Vec *basis, P9Vec *curPos) {
    P9Vec *interp;
    Haze haze;
    P9Vec mat0[4];
    P9Vec mat1[4];
    P9Vec mat2[4];
    P9Vec p0;
    P9Vec diff;
    P9Vec interpolated;
    ShapeDrawParams *draw;
    int remain;
    P9Vec *m1 = mat1;
    P9Vec *m2 = mat2;
    int i;
    int idx;
    int seed;
    float segLen;
    float acc;

    int dbIndex;
    u32 texture;
    float scale;
    func_01B033E0(m1, m2);
    Sg_GetDBuffDC(&dbIndex);
    texture = (dbIndex & 1) ? 0xD00 : 0;
    haze.color.x = 136.0f;
    haze.color.y = 120.0f;
    haze.color.w = haze.color.z = 128.0f;
    haze.table = m1;
    haze.matrix = m1;
    haze.size.vector.x = 0.0f;
    haze.size.vector.y = 0.0f;
    haze.size.vector.z = 1.0f;
    haze.size.vector.w = 1.0f;
    func_002DD0C0(mat0, m2);
    mat0[3].x = mat0[3].y = mat0[3].z = mat0[3].w = 0.0f;
    func_002DCE08(&haze.size, mat0, &haze.size);
    {
        unsigned long tex = 0x28020000;
        /* DEBT(FAKE): Handwritten template uses or to control the emitted instructions. */
        __asm__("or %0,%0,%1" : "+r"(tex) : "r"(texture));
        haze.tex0 = tex | ((unsigned long)0xA000 << 18);
    }
    haze.scissor = D_006F2CE0[10];
    haze.xyoffset = D_006F2CE0[8];
    haze.size.draw.flags = 0;
    draw = &D_01B00730;
    draw->matrix = mat0;
    draw->secondMatrix = 0;

    {
        P9Vec *dst = ShapeTrailSample(tr, tr->head);
        MMI_COPY_VEC_A3(dst, curPos);
    }
    tr->valid[tr->head] = 1;
    idx = tr->head;
    {
        int h = idx + 1;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }

    remain = 32;
    seed = tr->seed;
    segLen = 0.0f;
    acc = segLen;
    ShapePlayerTick(&tr->animation);
    for (i = 0; i < tr->steps; i++) {
        if (segLen <= acc) {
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
            /* DEBT(FAKE): Handwritten template uses mtc1 to control the emitted instructions. */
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
            interp = &interpolated;
            MMI_COPY_VEC_A3(interp, &p0);
        } else {
            interp = &interpolated;
            func_002DD998(interp, &diff, acc / segLen);
            func_002DD020(interp, &p0, interp);
            acc += tr->spacing;
        }

        {
            float t = (float)(i + 1) / (float)tr->steps;
            scale = tr->startScale * (1.0f - t) + tr->endScale * t;
            interpolated.w = 1.0f;
            func_002DD128(mat0);
            func_002DD998(&mat0[0], &basis[0], scale);
            func_002DD998(&mat0[1], &basis[1], scale);
            func_002DD998(&mat0[2], &basis[2], scale);
            func_002DD1C8(mat0, mat0, ((float)(seed - 0x7FFF) * (1.0f / 32768.0f)) * 3.1415927f);
            func_002DCE08(&mat0[3], m2, interp);
            MMI_COPY_VEC_A3(&haze.pos, &mat0[3]);
            func_002DCE38(mat0, m1, mat0);
        }

        if (draw->color.channel[3] != 0) {
            draw->packet = func_002CD590(SeededTrailImage(tr, seed), draw);
            haze.packet = (u8 *)draw->packet + 16;
            haze.height = haze.width = scale * 1.5f;
            func_002830A0(&haze);
            if (func_002832F0(&haze)) {
                u8 *packet = draw->packet;
                func_002B2AD8(packet, ((u32)haze.packet - (u32)packet) >> 4, haze.depth / 0x3000, 0);
                draw->packet = haze.packet;
            }
        }
    }
}
