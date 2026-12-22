#include "../../camera_commands.h"

void EgoCam_set_target_damp(CameraValue *a)
{
    u8 *p = a->object;
    p[0x139] = 0;
    *(float *)(p + 0x64) = a->value;
}
