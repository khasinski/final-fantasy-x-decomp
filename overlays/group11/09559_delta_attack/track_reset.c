#include "shared/camera/scene_camera.h"

void effect_camera_reset_tracks(SceneCamera *p)
{
    p->eyeTrack.mode = 0;
    p->refTrack.mode = 0;
    p->rollTrack.mode = 0;
    p->depthTrack.mode = 0;
}
