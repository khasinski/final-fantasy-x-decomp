#define PARTICLE_SCENE ParticleScene9607
#define EFFECT D_01B0A988
#define RESOURCES D_01B0A860
#define GET_ANIMATION particle_mgr_get_shape_anim
#define GET_HEIGHT effect_target_get_ground_y
#define SCALE_MATRIX mtx_scale_xyz
#define ALLOC_SLOT animated_particle_pool_alloc
#define PLAY_SHAPE shape_player_init
#define END_TASK effect_task_free
#define EMIT_SLOTS func_01B01F40
#define ANIMATION_ID 9
#include "../../emit_timed_slots.inc.c"
