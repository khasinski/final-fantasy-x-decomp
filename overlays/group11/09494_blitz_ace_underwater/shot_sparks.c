#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "scene.h"

extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern P8PObj *particle_obj_pool_alloc(void);

#include "group11/09437_blitz_ace/blitz_ace_ball_shot_sparks.inc.c"
