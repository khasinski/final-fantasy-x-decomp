/* One function shared by containers 09563, 09711: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
#include "shared/math/vector_ops.h"

void SHARED_FN(SceneCamera *s)
{
    float eye[4] __attribute__((aligned(16)));
    float ref[4] __attribute__((aligned(16)));
    int cam;

    if (Sg_GetCurExecFrames() != 0) {
        u8 mode;
        SHARED_S1(&s->refTrack, s->ref);
        SHARED_S1(&s->eyeTrack, s->eye);
        SHARED_S2(&s->rollTrack, &s->roll);
        SHARED_S3(&s->depthTrack, &s->screenDepth);
        mode = s->mode;
        if (mode != 0) {
            if (mode == 1) {
                SHARED_S4(s);
            } else {
                printf(SHARED_S5, mode);
                SHARED_S6(14, SHARED_S7, 305);
            }
        }
    }
    if (s->active == 1) {
        if (s->useMatrix == 0) {
            copy_vec(eye, s->eye);
            copy_vec(ref, s->ref);
        } else {
            sceVu0ApplyMatrix(eye, s->transform, s->eye);
            sceVu0ApplyMatrix(ref, s->transform, s->ref);
        }
        cam = SHARED_S8;
        MsCameraSetRect(cam, 1, eye);
        MsCameraSetRect(cam, 0, ref);
        MsCameraSetRoll(cam, s->roll);
        MsCameraSetScrDpt(cam, s->screenDepth);
        ref[0] = 0.0f;
        ref[1] = 0.0f;
        ref[2] = 0.0f;
        ref[3] = 1.0f;
        SHARED_S9(ref);
        Cam_GetPos(SHARED_S8, 1, &eye[0], &eye[1], &eye[2]);
        eye[3] = 1.0f;
        eye[1] = 0.0f;
        op_num(SHARED_S10, (double)SHARED_S11(ref, eye));
    }
}
