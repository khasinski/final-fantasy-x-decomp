#define EFFECT g_scene_work
#define RESOURCES g_particle_mgr
#define ALLOC_SLOT animated_particle_pool_alloc
#define GET_ANIMATION particle_mgr_get_shape_anim
#define PLAY_SHAPE shape_player_init
#define EMIT_ORIGIN hellfire_emit_origin_sparks
#include "group11/09607_hellfire/origin_slots_emit.inc.c"
