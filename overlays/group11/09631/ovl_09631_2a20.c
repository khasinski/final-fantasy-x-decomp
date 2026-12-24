#include "common.h"

extern u8 *g_scene_work;

void bahamut_summon_rise_step(void)
{
    u8 *v1 = g_scene_work;
    *(float *)(v1 + 0xA54) -= 15.0f;
}

void bahamut_summon_decel_rise_step(void)
{
    u8 *v1 = g_scene_work;
    float f = *(float *)(v1 + 0xA84) - *(float *)(v1 + 0xA94);

    *(float *)(v1 + 0xA84) = f;
    *(float *)(v1 + 0xA54) -= f;
}

void bahamut_summon_fade_wing_trails(void)
{
    *(int *)(g_scene_work + 0x3154) = 0;
}
