#include "effect_camera.h"

float CAMERA_RANDOM(float a);

void CAMERA_SHAKE(EffectCamera *s)
{
    EffectCameraShake *p = &s->shake;
    s32 i;
    float sum;

    sum = 0.0f;
    for (i = 0; i < p->samples1; i++) {
        sum += CAMERA_RANDOM(p->amplitude1);
    }
    s->position.x += sum;
    s->position.y += sum;
    s->position.z += sum;

    sum = 0.0f;
    for (i = 0; i < p->samples0; i++) {
        sum += CAMERA_RANDOM(p->amplitude0);
    }
    s->target.x += sum;
    s->target.y += sum;
    s->target.z += sum;
}
