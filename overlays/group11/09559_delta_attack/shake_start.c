#include "shared/camera/scene_camera.h"

void effect_camera_shake_start(SceneCamera *p, int a, int b, float x, float y)
{
    CameraShake *r = &p->shake;
    r->eyeAmplitude = x;
    r->refAmplitude = y;
    r->eyeSamples = a;
    r->refSamples = b;
    p->mode = 1;
}
