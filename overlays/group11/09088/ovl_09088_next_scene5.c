#include "scene.h"

int MsSetChrVisible(int, int);

void func_01B01228(int i, int visible)
{
    MsSetChrVisible(effect_target_get_chr_id(i), visible);
}

void func_01B01258(int visible)
{
    MsSetChrVisible(1, visible);
}
