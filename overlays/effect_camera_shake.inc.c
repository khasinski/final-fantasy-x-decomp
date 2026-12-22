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
    s->ref1.x += sum;
    s->ref1.y += sum;
    s->ref1.z += sum;

    sum = 0.0f;
    for (i = 0; i < p->samples0; i++) {
        sum += CAMERA_RANDOM(p->amplitude0);
    }
    s->ref0.x += sum;
    s->ref0.y += sum;
    s->ref0.z += sum;
}
