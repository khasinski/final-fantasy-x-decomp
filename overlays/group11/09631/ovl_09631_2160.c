#include "common.h"

extern u8 *g_scene_work;

void Sg_SetFocus(int a0, int a1);
void effect_color_flash_start(void *a0, int a1);

void dark_bahamut_summon_intro_flash_start(void)
{
    u8 *s0 = g_scene_work;
    u8 *p;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    p = s0 + 0xAA0;
    p[0x80] = 0xFF;
    p[0x81] = 0xFF;
    p[0x82] = 0xFF;
    p[0x83] = 0x80;
    p[0x84] = 0xFF;
    p[0x85] = 0xFF;
    p[0x86] = 0xFF;
    p[0x98] = 0x48;
    p[0x87] = 0;
    *(int *)(p + 0x88) = 0;
    p[0x99] = 0;
    effect_color_flash_start(p, 0x28);
}
