#include "shared/camera/camera_commands.h"
#include "cam_type.h"
#include "shared/battle/resident_api.h"

void EgoCam_start_orbit(CameraAngularAxes *msg)
{
    float offset[4];
    EgoCam *camera = msg->object;
    s32 i;

    switch (msg->mode) {
    case 0:
        camera->baseRoll = camera->roll;
        for (i = 0; i < 3; i++) {
            camera->angleRate[i] = msg->rates[i];
            camera->angles[i] = msg->angles[i];
            if (msg->angles[i] < 0) {
                camera->angles[i] = -camera->angles[i];
                camera->angleLeft[i] = -1.0f;
            } else {
                camera->angleLeft[i] = 1.0f;
            }
        }
        break;
    case 1:
        camera->baseRoll = camera->roll;
        for (i = 0; i < 3; i++) {
            camera->angleRate[i] = msg->rates[i];
            camera->angles[i] = msg->angles[i];
            if (msg->angles[i] < 0) {
                camera->angles[i] = -camera->angles[i];
                camera->angleRate[i] = -camera->angleRate[i];
                camera->angleLeft[i] = -1.0f;
            } else {
                camera->angleLeft[i] = 1.0f;
            }
        }
        break;
    default:
        return;
    }

    camera->flags |= 9;
    camera->angleMode = msg->mode;
    sceVu0SubVector(offset, &camera->eye, &camera->target);
    camera->distance.x = offset[0];
    camera->distance.y = offset[1];
    camera->distance.z = offset[2];
}

void EgoCam_set_roll(CameraAngle *msg)
{
    EgoCam *camera = msg->object;
    float roll = (float)msg->angle * 3.1415927f * (1.0f / 32768.0f);
    camera->baseRoll = roll;
    camera->roll = roll;
    camera->angles[2] = msg->angle;
    camera->angleLeft[2] = 0.0f;
}
