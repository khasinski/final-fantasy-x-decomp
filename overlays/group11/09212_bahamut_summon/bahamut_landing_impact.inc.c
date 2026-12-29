/* One function shared by containers 09212, 09643: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
#include "shared/particle/trail/model_trail.h"

void SHARED_FN(void)
{
    float rot[4];
    float ofs[4];
    FadeScene *scene;
    FadeActor *dust;
    BlurTrack *blur;
    ParticleShake *shake;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    scene = (FadeScene *)SHARED_S1;
    dust = &scene->actors[2];
    SHARED_S2(SHARED_S3, &scene->actors[6]);
    SHARED_S2(SHARED_S3, &scene->actors[7]);
    rot[0] = 0.0f;
    rot[1] = scene->set.yaw;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = -50.0f;
    ofs[3] = 1.0f;
    SHARED_S4(rot, scene->landing, ofs);
    scene->angles[1] = scene->set.yaw;
    scene->position[1] = scene->origin[1];
    SHARED_S5(-1, scene->model, scene->angles);
    SHARED_S6(SHARED_S3, dust, 2, 0.15f, 0x15, 0, 0);
    MMI_COPY_VEC_A3(dust->position, scene->origin);
    dust->rotation[1] = scene->set.yaw;
    dust->position[1] = scene->position[1] - 120.0f;
    SHARED_S6(SHARED_S3, &scene->actors[0], 0, 0.22500001f, 0x3A, 0, 0);
    MMI_COPY_VEC_A3(scene->actors[0].position, scene->origin);
    scene->actors[0].rotation[1] = scene->set.yaw;
    scene->actors[0].position[1] -= 1.0f;
    blur = &scene->blurs[1];
    blur->onFinish = 0;
    blur->start = 0x28;
    blur->delay = 0x28;
    blur->end = 0;
    SHARED_S7(blur, 0x96);
    shake = &scene->shake;
    SHARED_S8(shake, 0x1E);
    shake->curve[0][0] = 1.0f;
    shake->curve[0][1] = 1.0f;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 2.0f;
    shake->delay = 0x3A;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][2] = 0.0f;
    shake->flags |= 3;
    SHARED_S9(1);
}
