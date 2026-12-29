/* Draws a trail of an animated shape between the positions of the last 32 frames. The including file defines
 *   ANIMATED_TRAIL_DRAW   the function
 *   TRAIL_PAUSES          if the trail stands still while the scene is paused (needs shape_player_gated.h) */
#ifdef TRAIL_PAUSES
#define TRAIL_ADVANCES (Sg_GetCurExecFrames() != 0)
#define TRAIL_TICK ShapePlayerTickGated
#else
#define TRAIL_ADVANCES 1
#define TRAIL_TICK ShapePlayerTick
#endif

void ANIMATED_TRAIL_DRAW(AnimatedTrail *tr, EffectVec *basis, EffectVec *curPos)
{
    EffectVec mat0[4];
    EffectVec mat1[4];
    EffectVec mat2[4];
    EffectVec segStart;
    EffectVec diff;
    EffectVec interp;
    ShapeDrawParams *draw;
    int remain;
    EffectVec *screenMtx = mat1;
    EffectVec *cameraMtx = mat2;
    int i;
    int idx;
    float acc;
    float segLen;
    ShapeFrame *frame;

    effect_copy_screen_camera_mtx(screenMtx, cameraMtx);
    frame = TRAIL_TICK(&tr->animation);
    draw = &g_shape_draw_work;
    draw->matrix = mat0;
    draw->secondMatrix = 0;
    if (TRAIL_ADVANCES) {
        int h = tr->head + 1;
        tr->head = h;
        if (h >= 32) {
            tr->head = 0;
        }
    }
    {
        EffectVec *dst = ShapeTrailSample(tr, tr->head);
        MMI_COPY_VEC_A3(dst, curPos);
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
            sceVu0ApplyMatrix(&mat0[3], cameraMtx, &interp);
            sceVu0MulMatrix(mat0, screenMtx, mat0);
        }

        if (SHAPE_RGBA(*draw)[3] != 0) {
            draw->packet = op_shape_draw((u8 *)tr->animation.data + frame->offset, draw);
        }
    }
}
