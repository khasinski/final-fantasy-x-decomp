#include "seeded_trail.h"
#include "vu0.h"
#include "ffx/types.h"

#include "ovl_resident.h"
extern ShapeDrawParams D_01B00730;

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void *op_shape_draw(void *, ShapeDrawParams *);

typedef struct {
    EffectVec pos;
    EffectVec color;
    void *table;
    u8 *packet;
    void *matrix;
    s32 depth;
    union {
        EffectVec vector;
        struct { float xyz[3]; s32 flags; } draw;
    } size;
    unsigned long tex0, scissor, xyoffset;
    float width, height;
} Haze;
extern unsigned long g_GsEnvInitPacket[];
extern void KeHaze_InitDrawRegs(Haze *);
extern int KeHaze_MkGifPk(Haze *);
extern void op_packet_add_ot_model(void *, u32, s32, int);

void seeded_trail_draw_haze(SeededTrail *tr, EffectVec *basis, EffectVec *curPos) {
    EffectVec *interp;
    Haze haze;
    EffectVec mat0[4];
    EffectVec mat1[4];
    EffectVec mat2[4];
    EffectVec p0;
    EffectVec diff;
    EffectVec interpolated;
    ShapeDrawParams *draw;
    int remain;
    EffectVec *m1 = mat1;
    EffectVec *m2 = mat2;
    int i;
    int idx;
    int seed;
    float segLen;
    float acc;

    int dbIndex;
    u32 texture;
    float scale;
    effect_copy_screen_camera_mtx(m1, m2);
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
    sceVu0CopyMatrix(mat0, m2);
    mat0[3].x = mat0[3].y = mat0[3].z = mat0[3].w = 0.0f;
    sceVu0ApplyMatrix(&haze.size, mat0, &haze.size);
    {
        unsigned long tex = 0x28020000;
        /* DEBT(FAKE): Handwritten template uses or to control the emitted instructions. */
        __asm__("or %0,%0,%1" : "+r"(tex) : "r"(texture));
        haze.tex0 = tex | ((unsigned long)0xA000 << 18);
    }
    haze.scissor = g_GsEnvInitPacket[10];
    haze.xyoffset = g_GsEnvInitPacket[8];
    haze.size.draw.flags = 0;
    draw = &D_01B00730;
    draw->matrix = mat0;
    draw->secondMatrix = 0;

    {
        EffectVec *dst = ShapeTrailSample(tr, tr->head);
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
            sceVu0SubVector(&diff, &tr->position[prev], &p0);
            /* DEBT(FAKE): Handwritten template uses mtc1 to control the emitted instructions. */
            VU0_LENGTH_XYZ_A3(segLen, &diff);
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
            sceVu0ScaleVectorXYZ(interp, &diff, acc / segLen);
            sceVu0AddVector(interp, &p0, interp);
            acc += tr->spacing;
        }

        {
            float t = (float)(i + 1) / (float)tr->steps;
            scale = tr->startScale * (1.0f - t) + tr->endScale * t;
            interpolated.w = 1.0f;
            sceVu0UnitMatrix(mat0);
            sceVu0ScaleVectorXYZ(&mat0[0], &basis[0], scale);
            sceVu0ScaleVectorXYZ(&mat0[1], &basis[1], scale);
            sceVu0ScaleVectorXYZ(&mat0[2], &basis[2], scale);
            sceVu0RotMatrixZ(mat0, mat0, ((float)(seed - 0x7FFF) * (1.0f / 32768.0f)) * 3.1415927f);
            sceVu0ApplyMatrix(&mat0[3], m2, interp);
            MMI_COPY_VEC_A3(&haze.pos, &mat0[3]);
            sceVu0MulMatrix(mat0, m1, mat0);
        }

        if (draw->color.channel[3] != 0) {
            draw->packet = op_shape_draw(SeededTrailImage(tr, seed), draw);
            haze.packet = (u8 *)draw->packet + 16;
            haze.height = haze.width = scale * 1.5f;
            KeHaze_InitDrawRegs(&haze);
            if (KeHaze_MkGifPk(&haze)) {
                u8 *packet = draw->packet;
                op_packet_add_ot_model(packet, (u32)(haze.packet - packet) >> 4, haze.depth / 0x3000, 0);
                draw->packet = haze.packet;
            }
        }
    }
}
