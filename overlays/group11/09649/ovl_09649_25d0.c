#define PARTICLE_SCENE ParticleScene9649
#define EFFECT D_01B0B1F8
#define RESOURCES D_01B0B130
#define GET_ANIMATION particle_mgr_get_shape_anim
#define GET_HEIGHT effect_target_get_ground_y
#define SCALE_MATRIX mtx_scale_xyz
#define ALLOC_SLOT animated_particle_pool_alloc
#define PLAY_SHAPE shape_player_init
#define END_TASK effect_task_free
#define EMIT_SLOTS func_01B025D0
#define ANIMATION_ID 5
#include "../../emit_timed_slots.inc.c"
