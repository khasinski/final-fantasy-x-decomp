#include "common.h"

typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x3C];
    void *p104;
} Sub5F0;

typedef struct {
    u8 pad00[0x5F0];
    Sub5F0 s5F0;
    u8 pad6F8[0x1818];
    float f1F10;
} Work2CC8;

extern u8 g_particle_mgr[];
extern Work2CC8 *g_scene_work;
extern void blitz_ace_track_ball_opt6_once(void *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);

void blitz_ace_kick_flash_start(void)
{
    Work2CC8 *w = g_scene_work;
    Sub5F0 *s = &w->s5F0;

    particle_mgr_start(g_particle_mgr, s, 5, 13, 0, 0, 0.00700000022f);
    s->fC0 = 0.785398185f;
    s->p104 = (void *)blitz_ace_track_ball_opt6_once;
    s->fC4 = w->f1F10;
}
