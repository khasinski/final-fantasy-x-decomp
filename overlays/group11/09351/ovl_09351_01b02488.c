#define MESH_MODEL_TABLE D_01B0D6B8
#define MESH_SCENE ParticleScene9351
#define MESH_WORK D_01B0E828
#define MESH_PREPARE hellfire_draw_state_init
#define MESH_MODEL_ENTRY particle_mgr_get_resource
#define MESH_ROTATE mtx_rot_zxy
#define MESH_SCALE mtx_scale_xyz
#define MESH_DRAW hellfire_draw_mesh_mtx
#define MESH_FIRST_MODEL 26
#include "draw_model_particles.h"

#define SHARED_FN hellfire_draw_model_particles
#include "shared/ovl_09351_01b02488_09351.inc.c"
#undef SHARED_FN
