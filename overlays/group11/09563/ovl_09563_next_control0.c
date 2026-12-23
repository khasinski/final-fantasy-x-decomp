#include "common.h"

extern u16 D_01B07000[], D_01B07008[], D_01B07010[];

u16 scene_pad_get_held(int i)
{
    return D_01B07000[i];
}

u16 scene_pad_get_released(int i)
{
    return D_01B07008[i];
}

u16 scene_pad_get_trigger(int i)
{
    return D_01B07010[i];
}
