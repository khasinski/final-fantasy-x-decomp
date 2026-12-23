#include "common.h"

typedef struct {
    u8 pad0[0xD0];
    float pos[4];
    u8 padE0[0x50];
} Ovl09474Obj_01b02bd8;

typedef struct {
    Ovl09474Obj_01b02bd8 obj[9];
    u8 padAB0[0x220];
    float vecCD0[4];
    u8 padCE0[0x160];
    u8 bufE40[0x84];
} Ovl09474State_01b02bd8;

extern u8 g_particle_mgr;
extern Ovl09474State_01b02bd8 *g_scene;

extern void yiSetBackColor(void *);
extern void effect_get_saved_back_color(void *);
extern void particle_mgr_free(void *, void *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void yojimbo_summon_portal_close_fade(void) {
    int c[4];
    Ovl09474State_01b02bd8 *s = g_scene;
    u8 *p = s->bufE40;

    effect_screen_fade_gray_start(p, 75, 0, 0.0f, 0.3f);
    *(float *)(p + 0x0C) = 0.0f;
    *(float *)(p + 0x1C) = 1.0f;
    particle_mgr_free(&g_particle_mgr, &s->obj[8]);
    s->obj[1].pos[1] = s->vecCD0[1];
    s->obj[0].pos[1] = s->vecCD0[1];
    s->obj[7].pos[1] += 3000.0f;
    effect_get_saved_back_color(c);
    yiSetBackColor(c);
}
