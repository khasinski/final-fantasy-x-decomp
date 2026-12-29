#include "shared/ego/camera/camera_types.h"
#include "shared/ego/node/node_visit.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "shared/draw/vu0_overlay.h"

#define ANGLE_SIN(a) eff_sin_t[((a) & 0xFFFF) >> 4]
#define ANGLE_COS(a) eff_sin_t[(((a) + 0x4000) & 0xFFFF) >> 4]

#include "shared/ego/math/mtx_mul.h"
extern void MsCameraSetRect(int id, int which, void *position);
extern void MsCameraSetRoll(int id, float roll);

/* Rotation about z, x and y; 0x10000 = full turn. */
static inline void make_rotation_zxy(float (*out)[4], int *angle)
{
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = ANGLE_SIN(angle[2]);
    c = ANGLE_COS(angle[2]);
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

    s = ANGLE_SIN(angle[0]);
    c = ANGLE_COS(angle[0]);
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

    s = ANGLE_SIN(angle[1]);
    c = ANGLE_COS(angle[1]);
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
    ego_mtx_mul(out, m0, m1);
}

/* EgoCam_visit of a version that has no screen offset. */
void EgoCam_visit_no_screen_offset(EgoIter *visit)
{
    float matrix[4][4];
    int angle[4];
    EgoIter eyeVisit;
    EgoIter targetVisit;

    EgoVisitChildren(visit);

    if (visit->done & 1) {
        EgoCam *cam = (EgoCam *)visit->cur;
        EgoFloat4 *eye;
        int i;

        if (cam->eyeSource != 0) {
            eyeVisit.cur = &cam->eyeSource->node;
            eyeVisit.mark = visit->mark;
            EgoVisitNode(&eyeVisit);
            {
                EgoFloat4 *src = &((EgoVec *)eyeVisit.cur)->v;
                EgoFloat4 *dst = &cam->eyeGoal;
                VU0_COPY_VEC_VF31(dst, src);
            }
        }
        if (cam->targetSource != 0) {
            targetVisit.cur = &cam->targetSource->node;
            targetVisit.mark = visit->mark;
            EgoVisitNode(&targetVisit);
            {
                EgoFloat4 *src = &((EgoVec *)targetVisit.cur)->v;
                EgoFloat4 *dst = &cam->targetGoal;
                VU0_COPY_VEC_VF31(dst, src);
            }
        }

        switch (cam->eyeMode) {
        case 0:
            eye = &cam->eye;
            OVL_CAMERA_TRACK_X(eye);
            break;
        case 1:
            cam->moveLeft -= 1.0f / 30.0f;
            if (cam->moveLeft < 0.0f) {
                cam->moveLeft = 0.0f;
            }
            sceVu0ScaleVector(matrix[0], &cam->moveDelta, cam->moveLeft / cam->moveTime);
            eye = &cam->eye;
            sceVu0SubVector(eye, &cam->moveEnd, matrix[0]);
            cam->eye.w = 1.0f;
            break;
        default:
            eye = &cam->eye;
            break;
        }

        if (cam->targetMode == 0) {
            OVL_CAMERA_TRACK_Y(eye);
        }

        if (cam->depthMode == 0) {
            cam->rampLeft.w *= cam->rampRate.w;
            cam->depth = cam->rampEnd.w + cam->rampDelta.w * cam->rampLeft.w;
        }

        switch (cam->angleMode) {
        case 0:
            cam->angleLeft[0] *= cam->angleRate[0];
            cam->angleLeft[1] *= cam->angleRate[1];
            cam->angleLeft[2] *= cam->angleRate[2];
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                if (cam->angleRate[i] > 0.0f) {
                    cam->angleLeft[i] -= cam->angleRate[i];
                    if (cam->angleLeft[i] <= 0.0f) {
                        cam->angleLeft[i] = 0.0f;
                    }
                } else {
                    cam->angleLeft[i] -= cam->angleRate[i];
                    if (cam->angleLeft[i] > 0.0f) {
                        cam->angleLeft[i] = 0.0f;
                    }
                }
            }
            break;
        }

        for (i = 0; i < 3; i++) {
            if (cam->angleLeft[i] < 0.0f) {
                angle[i] = -cam->angles[i];
            } else {
                angle[i] = cam->angles[i];
            }
            angle[i] -= (int)((float)cam->angles[i] * cam->angleLeft[i]);
        }

        cam->roll = cam->baseRoll + (float)angle[2] * 3.1415927f * (1.0f / 32768.0f);
        angle[2] = 0;
        make_rotation_zxy(matrix, angle);

        if ((cam->flags & 8) != 0) {
            if ((cam->flags & 1) != 0) {
                OVL_CAMERA_BACK(eye, matrix);
            }
        }

        MsCameraSetRect(cam->id, 1, &cam->target);
        MsCameraSetRect(cam->id, 0, eye);
        MsCameraSetRoll(cam->id, cam->roll);
        MsCameraSetScrDpt(cam->id, cam->depth);
    }
}
