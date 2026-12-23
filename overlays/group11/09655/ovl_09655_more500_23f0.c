#include "common.h"

extern u16 D_01B0B9C8[], D_01B0B9D0[], D_01B0B9D8[];

u16 scene_pad_get_released(int i)
{
    return D_01B0B9D0[i];
}
