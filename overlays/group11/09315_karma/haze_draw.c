#include "shared/particle/trail/seeded_trail.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "ffx/haze.h"
#include "ffx/types.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern ShapeDrawParams g_shape_draw_work;

extern void *op_shape_draw(void *, ShapeDrawParams *);

extern unsigned long g_GsEnvInitPacket[];
extern void op_packet_add_ot_model(void *, s32, s32, int);

static inline void hazeSetFlags(KeHazeArg *a, s32 flags)
{
    __builtin_memcpy(&a->offset[3], &flags, sizeof(flags));
}

void seeded_trail_draw_haze(SeededTrail *tr, EffectVec *basis, EffectVec *curPos) {
    EffectVec *interp;
    KeHazeArg haze;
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
    haze.color[0] = 136.0f;
    haze.color[1] = 120.0f;
    haze.color[3] = haze.color[2] = 128.0f;
    haze.tbl = m1;
    haze.mtx = m1;
    haze.offset[0] = 0.0f;
    haze.offset[1] = 0.0f;
    haze.offset[2] = 1.0f;
    haze.offset[3] = 1.0f;
    sceVu0CopyMatrix(mat0, m2);
    mat0[3].x = mat0[3].y = mat0[3].z = mat0[3].w = 0.0f;
    sceVu0ApplyMatrix(haze.offset, mat0, haze.offset);
    {
        unsigned long tex = 0x28020000;
        OVL_OR(tex, texture);
        haze.tex0 = tex | ((unsigned long)0xA000 << 18);
    }
    haze.scissor = g_GsEnvInitPacket[10];
    haze.xyoffset = g_GsEnvInitPacket[8];
    hazeSetFlags(&haze, 0);
    draw = &g_shape_draw_work;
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
        SHAPE_RGBA(*draw)[0] = (tr->endColor.rgba[0] * i + tr->startColor.rgba[0] * (tr->steps - i)) / tr->steps;
        SHAPE_RGBA(*draw)[1] = (tr->endColor.rgba[1] * i + tr->startColor.rgba[1] * (tr->steps - i)) / tr->steps;
        SHAPE_RGBA(*draw)[2] = (tr->endColor.rgba[2] * i + tr->startColor.rgba[2] * (tr->steps - i)) / tr->steps;
        SHAPE_RGBA(*draw)[3] = (tr->endColor.rgba[3] * i + tr->startColor.rgba[3] * (tr->steps - i)) / tr->steps;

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

        if (SHAPE_RGBA(*draw)[3] != 0) {
            draw->packet = op_shape_draw(SeededTrailImage(tr, seed), draw);
            haze.out = (u8 *)draw->packet + 16;
            haze.height = haze.width = scale * 1.5f;
            KeHaze_InitDrawRegs(&haze);
            if (KeHaze_MkGifPk(&haze)) {
                u8 *packet = draw->packet;
                op_packet_add_ot_model(packet, (u32)(haze.out - packet) >> 4, haze.depth / 0x3000, 0);
                draw->packet = haze.out;
            }
        }
    }
}
