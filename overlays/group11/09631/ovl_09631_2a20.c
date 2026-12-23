#include "common.h"

extern u8 *D_01B0A1E0;

void bahamut_summon_rise_step(void)
{
    u8 *v1 = D_01B0A1E0;
    *(float *)(v1 + 0xA54) -= 15.0f;
}

void bahamut_summon_decel_rise_step(void)
{
    u8 *v1 = D_01B0A1E0;
    float f = *(float *)(v1 + 0xA84) - *(float *)(v1 + 0xA94);

    *(float *)(v1 + 0xA84) = f;
    *(float *)(v1 + 0xA54) -= f;
}

void bahamut_summon_fade_wing_trails(void)
{
    *(int *)(D_01B0A1E0 + 0x3154) = 0;
}
