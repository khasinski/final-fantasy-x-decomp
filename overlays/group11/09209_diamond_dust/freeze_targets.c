#include "diamond_dust_scene.h"
#include "shared/battle/effect_api.h"

typedef struct {
    u8 pad00[0x30];
    int framesLeft;
} SlowTask;

extern P8Targets g_targets;
extern DiamondDustScene *g_scene_work;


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
    effect_screen_fade_gray_start(&s->restoreFade, 0.5f, 1.0f, 0x1E, 0x32);
}

void diamond_dust_targets_slow_step(SlowTask *w)
{
    DiamondDustScene *s = g_scene_work;
    int t = w->framesLeft;
    int i;

    if (t > 0) {
        t--;
        w->framesLeft = t;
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
    FadeActor *it = &s->particles[s->iceBlockParticle];

    it->flags |= 1;
    s->particles[4].flags |= 1;
}

void diamond_dust_ice_layers_show(void)
{
    DiamondDustScene *s = g_scene_work;
    FadeActor *it = &s->particles[s->iceBlockParticle];

    it->flags &= ~1;
    s->particles[4].flags &= ~1;
}
