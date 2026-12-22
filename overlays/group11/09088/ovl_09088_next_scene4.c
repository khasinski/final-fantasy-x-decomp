#include "scene.h"

int MsGetChrFly(int);

int func_01B011D0(int i)
{
    return MsGetChrFly(effect_target_get_chr_id(i));
}
