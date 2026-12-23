#include "common.h"

extern u16 D_01B0B408[], D_01B0B410[], D_01B0B418[];

u16 scene_pad_get_released(int i)
{
    return D_01B0B410[i];
}
