#include "camera_commands.h"
#include "shared/ego/camera/cam_type.h"
#include "shared/battle/resident_api.h"

void EgoCam_start_orbit(CameraAngularAxes *a0)
{
    float tmp[4];
    EgoCam *obj = a0->object;
    s32 i;

    switch (a0->mode) {
    case 0:
        obj->baseRoll = obj->roll;
        for (i = 0; i < 3; i++) {
            obj->angleRate[i] = a0->rates[i];
            obj->angles[i] = a0->angles[i];
            if (a0->angles[i] < 0) {
                obj->angles[i] = -obj->angles[i];
                obj->angleLeft[i] = -1.0f;
            } else {
                obj->angleLeft[i] = 1.0f;
            }
        }
        break;
    case 1:
        obj->baseRoll = obj->roll;
        for (i = 0; i < 3; i++) {
            obj->angleRate[i] = a0->rates[i];
            obj->angles[i] = a0->angles[i];
            if (a0->angles[i] < 0) {
                obj->angles[i] = -obj->angles[i];
                obj->angleRate[i] = -obj->angleRate[i];
                obj->angleLeft[i] = -1.0f;
            } else {
                obj->angleLeft[i] = 1.0f;
            }
        }
        break;
    default:
        return;
    }

    obj->flags |= 9;
    obj->angleMode = a0->mode;
    sceVu0SubVector(tmp, &obj->eye, &obj->target);
    obj->distance.x = tmp[0];
    obj->distance.y = tmp[1];
    obj->distance.z = tmp[2];
}

void EgoCam_set_roll(CameraAngle *a0)
{
    EgoCam *obj = a0->object;
    float ang = (float)a0->angle * 3.1415927f * (1.0f / 32768.0f);
    obj->baseRoll = ang;
    obj->roll = ang;
    obj->angles[2] = a0->angle;
    obj->angleLeft[2] = 0.0f;
}
