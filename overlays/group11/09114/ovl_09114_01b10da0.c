#include "../../camera_commands.h"

void func_01B10DA0(CameraValue *a)
{
    u8 *p = a->object;
    p[0x139] = 0;
    *(float *)(p + 0x64) = a->value;
}
