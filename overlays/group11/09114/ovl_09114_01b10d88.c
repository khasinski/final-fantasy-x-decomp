#include "../../camera_commands.h"

void func_01B10D88(CameraValue *a)
{
    u8 *p = a->object;
    p[0x13A] = 0;
    *(float *)(p + 0x60) = a->value;
}
