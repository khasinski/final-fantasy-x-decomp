#include "particle_draw_setup.h"

#include "ovl_resident.h"
#include "vu0.h"
extern ParticleScene9351 *g_scene_work;
extern void effect_camera_init(int);
extern ParticleMeshTransform *effect_camera_get_slot(int);

void hellfire_camera_init(void)
{
    ParticleScene9351 *scene = g_scene_work;
    ParticleMeshTransform *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->active = 1;
    sceVu0UnitMatrix(obj->matrix);
    sceVu0RotMatrixY(obj->matrix, obj->matrix, scene->heading);
    MMI_COPY_VEC_A3(obj->matrix[3], scene->front);
}

void hellfire_draw_state_init(void)
{
    InitParticleDraw(&g_scene_work->draw);
}

extern u8 *g_ppp_packet_ptr;
extern void effect_copy_screen_camera_mtx(void *, void *);

#define SHARED_FN hellfire_draw_mesh_mtx
#define SHARED_S1 effect_copy_screen_camera_mtx
#define SHARED_S2 g_scene_work
#define SHARED_S3 g_ppp_packet_ptr
#include "shared/func_01B023E0_09351.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
