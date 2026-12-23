#include "common.h"

extern u16 D_01B0B2D8[], D_01B0B2E0[], D_01B0B2E8[];

u16 scene_pad_get_released(int i)
{
    return D_01B0B2E0[i];
}
