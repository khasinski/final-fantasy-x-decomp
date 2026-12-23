#define MESH_MODEL_TABLE D_01B0B130
#define MESH_SCENE ParticleScene9649
#define MESH_WORK D_01B0B1F8
#define MESH_PREPARE hellfire_draw_state_init
#define MESH_MODEL_ENTRY particle_mgr_get_resource
#define MESH_ROTATE mtx_rot_zxy
#define MESH_SCALE mtx_scale_xyz
#define MESH_DRAW hellfire_draw_mesh_mtx
#define MESH_FIRST_MODEL 13
#include "draw_model_particles.h"
#include "vu0_overlay.h"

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
#include "draw_model_particles.inc"
}
