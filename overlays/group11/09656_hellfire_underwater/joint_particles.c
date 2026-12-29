#define JOINT_COUNT 1
#define LOWERED_ORIGIN
#define PARTICLE_SCENE ParticleScene9607
#define EFFECT g_scene_work
#define RESOURCES g_particle_mgr
#define GET_ANIMATION particle_mgr_get_shape_anim
#define GET_HEIGHT effect_target_get_ground_y
#define GET_JOINT effect_target_get_bone_pos
#define ROTATE_MATRIX mtx_rot_zxy
#define ALLOC_SLOT animated_particle_pool_alloc
#define PLAY_SHAPE shape_player_init
#define EMIT_JOINT hellfire_slab_emitter_hold_step
#define ANIMATION_ID 9
#include "group11/09351_hellfire/joint_slots_emit.inc.c"
