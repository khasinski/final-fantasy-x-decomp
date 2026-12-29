#include "common.h"
#include "shared/yojimbo_scene.h"

extern void yiSetBackColor(void *);
extern void effect_get_saved_back_color(void *);
extern void particle_mgr_free(void *, void *);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);

void yojimbo_summon_portal_close_fade(void) {
    int backColor[4];
    YojimboWork *s = g_scene;
    P8Fade *fade = &s->fade;

    effect_screen_fade_gray_start(fade, 0.0f, 0.3f, 75, 0);
    fade->start[3] = 0.0f;
    fade->end[3] = 1.0f;
    particle_mgr_free(&g_particle_mgr, &s->particles[8]);
    s->particles[1].trans.f[1] = s->origin.f[1];
    s->particles[0].trans.f[1] = s->origin.f[1];
    s->particles[7].trans.f[1] += 3000.0f;
    effect_get_saved_back_color(backColor);
    yiSetBackColor(backColor);
}
