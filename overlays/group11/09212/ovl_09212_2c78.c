#include "common.h"

extern u8 *D_01B0A8E8;

void bahamut_summon_fade_wing_trails(void)
{
    *(int *)(D_01B0A8E8 + 0x31D4) = 0;
}
