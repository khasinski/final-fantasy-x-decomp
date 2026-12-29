/* Draws a trail of turned shapes between the positions of the last 32 frames. The including file defines
 *   SEEDED_TRAIL_DRAW   the function
 *   TRAIL_ZBIAS         if the shapes get a second matrix, three units nearer to the camera
 *   TRAIL_PAUSES        if the trail stands still while the scene is paused (needs shape_player_gated.h) */
#ifdef TRAIL_PAUSES
#define TRAIL_ADVANCES (Sg_GetCurExecFrames() != 0)
#define TRAIL_TICK ShapePlayerTickGated
#else
#define TRAIL_ADVANCES 1
#define TRAIL_TICK ShapePlayerTick
#endif

void SEEDED_TRAIL_DRAW(SeededTrail *tr, EffectVec *basis, float *curPos) {
    EffectVec mat0[4];
    EffectVec mat1[4];
    EffectVec mat2[4];
#ifdef TRAIL_ZBIAS
    EffectVec mat3[4];
#endif
    EffectVec segStart;
    EffectVec diff;
    EffectVec interp;
    ShapeDrawParams *draw;
    int remain;
    EffectVec *screenMtx = mat1;
    EffectVec *cameraMtx = mat2;
    int i;
    int idx;
    int seed;
    float segLen;
    float acc;

    effect_copy_screen_camera_mtx(screenMtx, cameraMtx);
    draw = &g_shape_draw_work;
    draw->matrix = mat0;
#ifdef TRAIL_ZBIAS
    draw->secondMatrix = mat3;
#else
    draw->secondMatrix = 0;
#endif

    {
        EffectVec *dst = ShapeTrailSample(tr, tr->head);
        MMI_COPY_VEC_A3(dst, curPos);
    }
    tr->valid[tr->head] = 1;
    idx = tr->head;
    if (TRAIL_ADVANCES) {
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
    TRAIL_TICK(&tr->animation);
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
            MMI_COPY_VEC_A3(&segStart, ShapeTrailSample(tr, idx));
            sceVu0SubVector(&diff, &tr->position[prev], &segStart);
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
            MMI_COPY_VEC_A3(&interp, &segStart);
        } else {
            sceVu0ScaleVectorXYZ(&interp, &diff, acc / segLen);
            sceVu0AddVector(&interp, &segStart, &interp);
            acc += tr->spacing;
        }

        {
            float t = (float)(i + 1) / (float)tr->steps;
            float scale = tr->startScale * (1.0f - t) + tr->endScale * t;
            interp.w = 1.0f;
            sceVu0UnitMatrix(mat0);
            sceVu0ScaleVectorXYZ(&mat0[0], &basis[0], scale);
            sceVu0ScaleVectorXYZ(&mat0[1], &basis[1], scale);
            sceVu0ScaleVectorXYZ(&mat0[2], &basis[2], scale);
            sceVu0RotMatrixZ(mat0, mat0, ((float)(seed - 0x7FFF) * (1.0f / 32768.0f)) * 3.1415927f);
            sceVu0ApplyMatrix(&mat0[3], cameraMtx, &interp);
#ifdef TRAIL_ZBIAS
            sceVu0CopyMatrix(mat3, mat0);
            mat3[3].z += -3.0f;
            sceVu0MulMatrix(mat3, screenMtx, mat3);
#endif
            sceVu0MulMatrix(mat0, screenMtx, mat0);
        }

        if (SHAPE_RGBA(*draw)[3] != 0) {
            draw->packet = op_shape_draw(SeededTrailImage(tr, seed), draw);
        }
    }
}
