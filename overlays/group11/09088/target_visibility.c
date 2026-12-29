#include "shared/target/target_list_scene.h"

int MsSetChrVisible(int, int);

void effect_target_set_visible(int i, int visible)
{
    MsSetChrVisible(effect_target_get_chr_id(i), visible);
}

void effect_target_set_visible_slot1(int visible)
{
    MsSetChrVisible(1, visible);
}
