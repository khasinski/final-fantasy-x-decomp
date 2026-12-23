#include "scene_camera.h"

void effect_camera_reset_tracks(SceneCamera *p)
{
    p->eyeTrack.mode = 0;
    p->refTrack.mode = 0;
    p->rollTrack.mode = 0;
    p->depthTrack.mode = 0;
}

void effect_camera_shake_start(SceneCamera *p, int a, int b, float x, float y)
{
    CameraShake *r = &p->shake;
    r->eyeAmplitude = x;
    r->refAmplitude = y;
    r->eyeSamples = a;
    r->refSamples = b;
    p->mode = 1;
}

void effect_camera_shake_stop(SceneCamera *p)
{
    p->mode = 0;
}
