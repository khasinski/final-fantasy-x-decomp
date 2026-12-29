#include "group11/09351_hellfire/particle_setup_draw.h"

#include "shared/battle/resident_api.h"
extern ParticleScene9607 *g_scene_work;
extern void effect_camera_init(int);
extern ParticleMeshTransform *effect_camera_get_slot(int);

#define SHARED_FN hellfire_camera_init
#define SHARED_S1 g_scene_work
#define SHARED_S2 effect_camera_init
#define SHARED_S3 effect_camera_get_slot
#include "shared/hellfire_camera_init.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void hellfire_draw_state_init(void)
{
    InitParticleDraw(&g_scene_work->draw);
}
extern void effect_copy_screen_camera_mtx(void *, void *);

#define SHARED_FN dark_hellfire_draw_mesh_mtx
#define SHARED_S1 effect_copy_screen_camera_mtx
#define SHARED_S2 g_scene_work
#include "shared/dark_hellfire_draw_mesh.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
