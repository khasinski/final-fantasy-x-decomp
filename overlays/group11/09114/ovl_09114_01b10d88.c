#include "../../camera_commands.h"

void EgoCam_set_eye_damp(CameraValue *a)
{
    u8 *p = a->object;
    p[0x13A] = 0;
    *(float *)(p + 0x60) = a->value;
}
