#define MESH_MODEL_TABLE g_particle_mgr
#define MESH_SCENE ParticleScene9649
#define MESH_WORK g_scene_work
#define MESH_PREPARE hellfire_draw_state_init
#define MESH_MODEL_ENTRY particle_mgr_get_resource
#define MESH_ROTATE mtx_rot_zxy
#define MESH_SCALE mtx_scale_xyz
#define MESH_DRAW hellfire_draw_mesh_mtx
#define MESH_FIRST_MODEL 13
#include "group11/09351_hellfire/model_particles_draw.h"
#include "shared/draw/vu0_overlay.h"

void hellfire_draw_slab_particles(void)
{
    float mtx[4][4];
    float rotatedCenter[4];
    MESH_SCENE *scene = MESH_WORK;
    Particle *particle;
    s32 i;
    MeshModelEntry *entry;
    float *displacement;

    MESH_PREPARE();
#include "group11/09351_hellfire/model_particles_draw.inc"
}
