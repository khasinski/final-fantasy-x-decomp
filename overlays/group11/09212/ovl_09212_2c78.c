#include "common.h"

extern u8 *g_scene_work;

void bahamut_summon_fade_wing_trails(void)
{
    *(int *)(g_scene_work + 0x31D4) = 0;
}
