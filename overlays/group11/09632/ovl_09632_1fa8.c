#include "scene.h"
#include "vu0.h"

extern u8 g_particle_mgr[];

extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_color_flash_start(void *, int);
extern void yiSetBackColor(int *);

void yojimbo_summon_portal_open_start(void)
{
    int arr[4];
    YojimboScene *s = g_scene_work;
    FadeActor *portal = &s->parts[8];
    ColorTrack *flash;

    particle_mgr_start(g_particle_mgr, portal, 8, 0, 0, 0, 0.01f);
    MMI_COPY_VEC_A3(portal->position, s->origin);

    portal->rotation[0] = -1.5707963705062866f;
    portal->rotation[1] = s->yaw;
    portal->position[1] -= 30.0f;

    flash = &s->portalFlash;
    flash->end[3] = 64;
    flash->delay = 130;
    flash->blend = 68;
    flash->start[3] = 0;
    flash->start[2] = 0;
    flash->start[1] = 0;
    flash->start[0] = 0;
    flash->end[0] = 0;
    flash->end[1] = 0;
    flash->end[2] = 0;
    flash->fix = 0;
    effect_color_flash_start(flash, 20);

    arr[0] = 0;
    arr[3] = 128;
    arr[1] = 0;
    arr[2] = 0;
    yiSetBackColor(arr);
}
