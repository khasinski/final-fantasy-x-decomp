#include "../../camera_commands.h"

void func_01B10CE8(CameraTarget *a)
{
    u32 v = (u32)a->target;
    a = (CameraTarget *)a->object;
    if (v != 0) {
        *(u32 *)((u8 *)a + 0x128) = v;
    } else {
        *(u32 *)((u8 *)a + 0x128) = 0;
    }
}

void func_01B10D08(CameraTarget *a)
{
    u32 v = (u32)a->target;
    a = (CameraTarget *)a->object;
    if (v != 0) {
        *(u32 *)((u8 *)a + 0x12C) = v;
    } else {
        *(u32 *)((u8 *)a + 0x12C) = 0;
    }
}
