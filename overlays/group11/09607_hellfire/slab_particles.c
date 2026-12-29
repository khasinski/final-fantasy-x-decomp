#define MESH_MODEL_TABLE g_particle_mgr
#define MESH_SCENE ParticleScene9607
#define MESH_WORK g_scene_work
#define MESH_PREPARE hellfire_draw_state_init
#define MESH_MODEL_ENTRY particle_mgr_get_resource
#define MESH_ROTATE mtx_rot_zxy
#define MESH_SCALE mtx_scale_xyz
#define MESH_DRAW dark_hellfire_draw_mesh_mtx
#define MESH_FIRST_MODEL 17
#include "group11/09351_hellfire/model_particles_draw.h"

#define SHARED_FN hellfire_draw_slab_particles
#include "group11/09351_hellfire/hellfire_slab_particles_draw.inc.c"
#undef SHARED_FN
