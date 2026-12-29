#include "scene_work.h"
#include "vu0.h"

extern u8 g_particle_mgr[];

extern void *particle_mgr_start(void *, void *, int, float, int, int, int);
extern void effect_color_flash_start(void *, int);
extern void yiSetBackColor(int *);

void yojimbo_summon_portal_open_start(void)
{
    int color[4];
    YojimboScene *scene = g_scene_work;
    FadeActor *portal = &scene->parts[8];
    ColorTrack *flash;

    particle_mgr_start(g_particle_mgr, portal, 8, 0.01f, 0, 0, 0);
    MMI_COPY_VEC_A3(portal->position, scene->origin);

    portal->rotation[0] = -1.5707963705062866f;
    portal->rotation[1] = scene->yaw;
    portal->position[1] -= 30.0f;

    flash = &scene->portalFlash;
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

    color[0] = 0;
    color[3] = 128;
    color[1] = 0;
    color[2] = 0;
    yiSetBackColor(color);
}
