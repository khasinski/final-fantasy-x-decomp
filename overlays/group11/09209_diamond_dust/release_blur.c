#include "shared/diamond_dust_scene.h"
#include "scene_globals.h"


void diamond_dust_ice_layers_free_blur(void)
{
    DiamondDustScene *scene = (DiamondDustScene *)g_scene_work;
    ScreenProjection *blur;

    particle_mgr_free(g_particle_mgr, &scene->particles[scene->iceBlockParticle]);
    particle_mgr_free(g_particle_mgr, &scene->particles[3]);
    particle_mgr_free(g_particle_mgr, &scene->particles[4]);
    blur = &scene->zoomBlurs[0];
    blur->rgba[0] = 0x80;
    blur->rgba[1] = 0x80;
    blur->rgba[2] = 0x80;
    blur->rgba[3] = 0x30;
    blur->mode = 4;
    blur->params[0] = 0.04f;
    blur->params[1] = 0.02f;
    blur->target = 0;
    blur->w110 = 0;
    blur->params[2] = 0.0f;
    effect_zoom_blur_start(blur, 0x14);
}
