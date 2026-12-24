#include "screen_projection.h"
#include "common.h"

extern u8 *g_scene_work;

void Sg_SetFocus(int a0, int a1);
void effect_color_flash_start(void *a0, int a1);
void effect_zoom_blur_start(void *a0, int a1, int a2);

void bahamut_summon_intro_flash_zoom_start(void)
{
    u8 *s0;
    u8 *a2;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    s0 = g_scene_work;
    a2 = s0 + 0xB00;
    a2[0x80] = 0xFF;
    a2[0x81] = 0xFF;
    a2[0x82] = 0xFF;
    a2[0x83] = 0;
    a2[0x84] = 0xFF;
    a2[0x85] = 0xFF;
    a2[0x86] = 0xFF;
    a2[0x87] = 0x80;
    a2[0x98] = 0x48;
    *(int *)(a2 + 0x88) = 0x5A;
    a2[0x99] = 0;
    effect_color_flash_start(a2, 0x14);
    a2 = s0 + 0xBA0;
    a2[0x80] = 0xFF;
    a2[0x81] = 0xFF;
    a2[0x82] = 0xFF;
    a2[0x83] = 0x80;
    a2[0x84] = 0xFF;
    a2[0x85] = 0xFF;
    a2[0x86] = 0xFF;
    a2[0x87] = 0;
    a2[0x98] = 0x48;
    *(int *)(a2 + 0x88) = 0x6E;
    a2[0x99] = 0;
    effect_color_flash_start(a2, 0x28);
    {
        ScreenProjection *p = (ScreenProjection *)(s0 + 0xD80);
        p->rgba[0] = 0x80;
        p->rgba[1] = 0x80;
        p->rgba[2] = 0x80;
        p->rgba[3] = 0x50;
        p->mode = 2;
        p->target = 0x80;
        p->params[0] = 0.01f;
        p->params[1] = 0.04f;
        p->params[2] = 0.02f;
        p->actor = 0;
        p->w110 = 0;
        effect_zoom_blur_start(p, 0x6E, 0x80);
    }
}
