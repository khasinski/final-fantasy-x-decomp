#include "common.h"

extern u16 g_pad_held[], g_pad_rept[], g_pad_trig[];

u16 scene_pad_get_released(int i)
{
    return g_pad_rept[i];
}
