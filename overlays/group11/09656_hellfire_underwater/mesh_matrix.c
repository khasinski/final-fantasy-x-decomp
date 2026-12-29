#include "group11/09351_hellfire/particle_setup_draw.h"

extern ParticleScene9607 *g_scene_work;
extern void effect_copy_screen_camera_mtx(void *, void *);

#define SHARED_FN dark_hellfire_draw_mesh_mtx
#define SHARED_S1 effect_copy_screen_camera_mtx
#define SHARED_S2 g_scene_work
#include "shared/dark_hellfire_draw_mesh.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
