#include "shared/camera/scene_camera.h"

void effect_camera_reset_tracks(SceneCamera *p)
{
    p->eyeTrack.mode = 0;
    p->refTrack.mode = 0;
    p->rollTrack.mode = 0;
    p->depthTrack.mode = 0;
}

void effect_camera_shake_start(SceneCamera *camera, int eyeSamples, int refSamples, float eyeAmplitude, float refAmplitude)
{
    CameraShake *shake = &camera->shake;
    shake->eyeAmplitude = eyeAmplitude;
    shake->refAmplitude = refAmplitude;
    shake->eyeSamples = eyeSamples;
    shake->refSamples = refSamples;
    camera->mode = 1;
}

void effect_camera_shake_stop(SceneCamera *p)
{
    p->mode = 0;
}
