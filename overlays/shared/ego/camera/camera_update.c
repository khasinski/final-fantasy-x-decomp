#include "shared/ego/node/node_visit.h"
#include "cam_type.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "shared/draw/vu0_overlay.h"

#include "shared/ego/math/mtx_mul.h"
extern void MsCameraSetRect(s32 cam, s32 idx, float *v);
extern void MsCameraSetRoll(s32 cam, float v);
extern void MsScreenOffsetID(int a, float x, float y);

static inline void make_rot_zxy(void *dst, s32 *rot) {
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = eff_sin_t[(s32)(rot[2] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[2] + 0x4000) & 0xFFFF) >> 4];

    m0[0][0] = c;
    m0[0][1] = s;
    m0[0][2] = 0.0f;
    m0[0][3] = 0.0f;
    m0[1][0] = -s;
    m0[1][1] = c;
    m0[1][2] = 0.0f;
    m0[1][3] = 0.0f;
    m0[2][0] = 0.0f;
    m0[2][1] = 0.0f;
    m0[2][2] = 1.0f;
    m0[2][3] = 0.0f;
    m0[3][0] = 0.0f;
    m0[3][1] = 0.0f;
    m0[3][2] = 0.0f;
    m0[3][3] = 1.0f;

    s = eff_sin_t[(s32)(rot[0] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[0] + 0x4000) & 0xFFFF) >> 4];

    m1[0][0] = 1.0f;
    m1[0][1] = 0.0f;
    m1[0][2] = 0.0f;
    m1[0][3] = 0.0f;
    m1[1][0] = 0.0f;
    m1[1][1] = c;
    m1[1][2] = s;
    m1[1][3] = 0.0f;
    m1[2][0] = 0.0f;
    m1[2][1] = -s;
    m1[2][2] = c;
    m1[2][3] = 0.0f;
    m1[3][0] = 0.0f;
    m1[3][1] = 0.0f;
    m1[3][2] = 0.0f;
    m1[3][3] = 1.0f;

    ego_mtx_mul(m1, m1, m0);

    s = eff_sin_t[(s32)(rot[1] & 0xFFFF) >> 4];
    c = eff_sin_t[(s32)((rot[1] + 0x4000) & 0xFFFF) >> 4];

    m0[0][0] = c;
    m0[0][1] = 0.0f;
    m0[0][2] = -s;
    m0[0][3] = 0.0f;
    m0[1][0] = 0.0f;
    m0[1][1] = 1.0f;
    m0[1][2] = 0.0f;
    m0[1][3] = 0.0f;
    m0[2][0] = s;
    m0[2][1] = 0.0f;
    m0[2][2] = c;
    m0[2][3] = 0.0f;

    {
        void *r_s1 = m0;
        ego_mtx_mul(dst, r_s1, m1);
    }
}

void EgoCam_visit(EgoIter *ctx) {
    float m0[4][4];
    s32 ang[4];
    EgoIter sub0;
    EgoIter sub1;

    EgoVisitChildren(ctx);
    if (ctx->done & 1) {
        void *obj = ctx->cur;
        EgoCam *node = obj;
        float *base;
        s32 i;

        if (node->eyeSource != 0) {
            sub0.cur = &node->eyeSource->node;
            sub0.mark = ctx->mark;
            EgoVisitNode(&sub0);
            {
                void *current = sub0.cur;
                EgoVec *source = current;
                float *src = &source->v.x;
                float *dst = &node->eyeGoal.x;
                VU0_COPY_VEC_VF31(dst, src);
            }
        }

        if (node->targetSource != 0) {
            sub1.cur = &node->targetSource->node;
            sub1.mark = ctx->mark;
            EgoVisitNode(&sub1);
            {
                void *current = sub1.cur;
                EgoVec *source = current;
                float *src = &source->v.x;
                float *dst = &node->targetGoal.x;
                VU0_COPY_VEC_VF31(dst, src);
            }
        }

        switch (node->eyeMode) {
        case 0:
            base = &node->eye.x;
            OVL_CAMERA_TRACK_X(base);
            break;
        case 1:
            node->moveLeft -= (1.0f / 30.0f);
            if (node->moveLeft < 0.0f) {
                node->moveLeft = 0.0f;
            }
            sceVu0ScaleVector(m0[0], &node->moveDelta, node->moveLeft / node->moveTime);
            base = &node->eye.x;
            sceVu0SubVector(base, &node->moveEnd, m0[0]);
            node->eye.w = 1.0f;
            break;
        default:
            base = &node->eye.x;
            break;
        }

        if (node->targetMode == 0) {
            OVL_CAMERA_TRACK_Y(base);
        }

        if (node->offsetMode == 0) {
            OVL_CAMERA_SHAKE(base);
        }

        if (node->depthMode == 0) {
            node->rampLeft.w *= node->rampRate.w;
            node->depth = node->rampEnd.w + node->rampDelta.w * node->rampLeft.w;
        }

        switch (node->angleMode) {
        case 0:
            node->angleLeft[0] *= node->angleRate[0];
            node->angleLeft[1] *= node->angleRate[1];
            node->angleLeft[2] *= node->angleRate[2];
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                if (node->angleRate[i] > 0.0f) {
                    node->angleLeft[i] -= node->angleRate[i];
                    if (node->angleLeft[i] <= 0.0f) {
                        node->angleLeft[i] = 0.0f;
                    }
                } else {
                    node->angleLeft[i] -= node->angleRate[i];
                    if (node->angleLeft[i] > 0.0f) {
                        node->angleLeft[i] = 0.0f;
                    }
                }
            }
            break;
        }

        for (i = 0; i < 3; i++) {
            if (node->angleLeft[i] < 0.0f) {
                ang[i] = -node->angles[i];
            } else {
                ang[i] = node->angles[i];
            }
            ang[i] -= (s32)((float)node->angles[i] * node->angleLeft[i]);
        }

        node->roll = node->baseRoll + (float)ang[2] * 3.1415927f * (1.0f / 32768.0f);
        ang[2] = 0;

        make_rot_zxy(m0, ang);

        if ((node->flags & 8) != 0) {
            if ((node->flags & 1) != 0) {
                OVL_CAMERA_BACK(base, m0);
            }
        }

        MsCameraSetRect(node->id, 1, &node->target.x);
        MsCameraSetRect(node->id, 0, base);
        MsCameraSetRoll(node->id, node->roll);
        MsScreenOffsetID(node->id, node->screenOffset.x, node->screenOffset.y);
        MsCameraSetScrDpt(node->id, node->depth);
    }
}
