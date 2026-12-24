#include "common.h"

typedef struct {
    int w00;
    int count;
} InfoE48;

typedef struct {
    u8 pad00[0x124];
    u16 flags124;
    u8 pad126[0x0A];
} Item130;

typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x08];
    float vecD0[4];
} Sub720_09209_01b03780;

typedef struct {
    u8 pad00[0xF0];
    u8 bF0;
    u8 bF1;
    u8 bF2;
    u8 bF3;
    u8 padF4[0x04];
    float fF8;
    float fFC;
    int w100;
    u8 pad104[0x0C];
    int w110;
    u8 pad114[0x0C];
    int w120;
    u16 h124;
    u8 pad126[0x02];
} Sub5DC0;

typedef struct {
    Item130 items[6];
    Sub720_09209_01b03780 sub720;
    u8 pad800[0x5560];
    u8 sub5D60[0x60];
    Sub5DC0 sub5DC0;
    u8 pad5EE8[0x390];
    float f6278;
    int arr627C[12];
    int idx62AC;
} OvlState_09209_01b03780;

typedef struct {
    u8 pad00[0x30];
    int w30;
} Work38B8;

extern InfoE48 g_targets;
extern OvlState_09209_01b03780 *g_scene_work;

extern void effect_target_set_motion_speed(int, int);
extern void effect_target_set_shade_color(int, float, float, float, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void diamond_dust_targets_tint_ice(void)
{
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_shade_color(i, 0.7f, 0.7f, 1.4f, 0x3C);
    }
}

void diamond_dust_targets_thaw_fade_out(void)
{
    OvlState_09209_01b03780 *s = g_scene_work;
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 0x3C);
    }
    effect_screen_fade_gray_start(s->sub5D60, 0x1E, 0x32, 0.5f, 1.0f);
}

void diamond_dust_targets_slow_step(Work38B8 *w)
{
    OvlState_09209_01b03780 *s = g_scene_work;
    int t = w->w30;
    int i;

    if (t > 0) {
        t--;
        w->w30 = t;
    }
    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_motion_speed(i, (s->arr627C[i] * t) / 60);
    }
}

void diamond_dust_targets_resume_motion(void)
{
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_motion_speed(i, -1);
    }
}

void diamond_dust_ice_layers_hide(void)
{
    OvlState_09209_01b03780 *s = g_scene_work;
    Item130 *it = &s->items[s->idx62AC];

    it->flags124 |= 1;
    s->items[4].flags124 |= 1;
}

void diamond_dust_ice_layers_show(void)
{
    OvlState_09209_01b03780 *s = g_scene_work;
    Item130 *it = &s->items[s->idx62AC];

    it->flags124 &= ~1;
    s->items[4].flags124 &= ~1;
}
