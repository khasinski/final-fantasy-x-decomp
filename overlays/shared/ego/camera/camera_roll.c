#include "cam_type.h"
#include "shared/camera/camera_commands.h"

void EgoCam_set_roll_rad(CameraAngle *msg)
{
    s32 v = msg->angle;
    EgoCam *o = msg->object;
    float f = (float)(v << 15) / 3.1415927f;
    o->angleLeft[2] = 0.0f;
    o->baseRoll = (float)v;
    o->roll = (float)v;
    o->angles[2] = (s16)f;
}
