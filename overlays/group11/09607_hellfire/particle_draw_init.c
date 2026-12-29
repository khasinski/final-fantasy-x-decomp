#include "group11/09351_hellfire/particle_setup_draw.h"

#include "shared/battle/resident_api.h"
extern ParticleScene9607 *g_scene_work;
extern void effect_camera_init(int);
extern ParticleMeshTransform *effect_camera_get_slot(int);

#include "hellfire_camera_init.inc.c"

void hellfire_draw_state_init(void)
{
    InitParticleDraw(&g_scene_work->draw);
}
extern void effect_copy_screen_camera_mtx(void *, void *);

#include "dark_hellfire_mesh_draw.inc.c"
