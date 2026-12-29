#include "shared/target/target_list_scene.h"

int MsGetChrFly(int);

int effect_target_is_flying(int i)
{
    return MsGetChrFly(effect_target_get_chr_id(i));
}
