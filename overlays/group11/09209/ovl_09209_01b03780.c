#include "scene.h"

typedef struct {
    u8 pad00[0x30];
    int w30;
} Work38B8;

extern P8Targets g_targets;
extern DiamondDustScene *g_scene_work;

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
    DiamondDustScene *s = g_scene_work;
    int i;

    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 0x3C);
    }
    effect_screen_fade_gray_start(&s->restoreFade, 0x1E, 0x32, 0.5f, 1.0f);
}

void diamond_dust_targets_slow_step(Work38B8 *w)
{
    DiamondDustScene *s = g_scene_work;
    int t = w->w30;
    int i;

    if (t > 0) {
        t--;
        w->w30 = t;
    }
    for (i = 0; i < g_targets.count; i++) {
        effect_target_set_motion_speed(i, (s->targetMotionSpeeds[i] * t) / 60);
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
    DiamondDustScene *s = g_scene_work;
    P8PObj *it = &s->particles[s->iceBlockParticle];

    it->flags |= 1;
    s->particles[4].flags |= 1;
}

void diamond_dust_ice_layers_show(void)
{
    DiamondDustScene *s = g_scene_work;
    P8PObj *it = &s->particles[s->iceBlockParticle];

    it->flags &= ~1;
    s->particles[4].flags &= ~1;
}
