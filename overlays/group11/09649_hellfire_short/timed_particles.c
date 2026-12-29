#define PARTICLE_SCENE ParticleScene9649
#define EFFECT g_scene_work
#define RESOURCES g_particle_mgr
#define GET_ANIMATION particle_mgr_get_shape_anim
#define GET_HEIGHT effect_target_get_ground_y
#define SCALE_MATRIX mtx_scale_xyz
#define ALLOC_SLOT animated_particle_pool_alloc
#define PLAY_SHAPE shape_player_init
#define END_TASK effect_task_free
#define EMIT_SLOTS hellfire_slab_pieces_emit_task
#define ANIMATION_ID 5
#include "group11/09351_hellfire/timed_slots_emit.inc.c"
