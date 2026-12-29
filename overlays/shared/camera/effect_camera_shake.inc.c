#include "effect_camera.h"

float CAMERA_RANDOM(float a);

void CAMERA_SHAKE(EffectCamera *camera)
{
    EffectCameraShake *p = &camera->shake;
    s32 i;
    float sum;

    sum = 0.0f;
    for (i = 0; i < p->samples1; i++) {
        sum += CAMERA_RANDOM(p->amplitude1);
    }
    camera->position.x += sum;
    camera->position.y += sum;
    camera->position.z += sum;

    sum = 0.0f;
    for (i = 0; i < p->samples0; i++) {
        sum += CAMERA_RANDOM(p->amplitude0);
    }
    camera->target.x += sum;
    camera->target.y += sum;
    camera->target.z += sum;
}
