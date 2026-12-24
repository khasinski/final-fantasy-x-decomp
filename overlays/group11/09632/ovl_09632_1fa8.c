#include "externs.h"
#include "vu0.h"

extern void particle_mgr_start(P8PppMgr *, DarkYojimboParticle *, int, int, int, P8PObjFn, float);
extern void effect_color_flash_start(void *, int);
extern void yiSetBackColor(int *);

void yojimbo_summon_portal_open_start(void)
{
    int arr[4];
    DarkYojimboWork *s = g_scene_work;
    DarkYojimboParticle *sub = &s->particles[8];
    ColorTrack *c20;

    particle_mgr_start(&g_particle_mgr, sub, 8, 0, 0, 0, 0.01f);
    MMI_COPY_VEC_A3(sub->trans, s->origin.f);

    sub->rot[0] = -1.5707963705062866f;
    sub->rot[1] = s->yaw;
    sub->trans[1] -= 30.0f;

    c20 = &s->flash;
    c20->end[3] = 64;
    c20->delay = 130;
    c20->blend = 68;
    c20->start[3] = 0;
    c20->start[2] = 0;
    c20->start[1] = 0;
    c20->start[0] = 0;
    c20->end[0] = 0;
    c20->end[1] = 0;
    c20->end[2] = 0;
    c20->fix = 0;
    effect_color_flash_start(c20, 20);

    arr[0] = 0;
    arr[3] = 128;
    arr[1] = 0;
    arr[2] = 0;
    yiSetBackColor(arr);
}
