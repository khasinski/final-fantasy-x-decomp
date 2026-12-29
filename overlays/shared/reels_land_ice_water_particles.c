#include "reels_scene_work.h"
#include "animated_particle_slot.h"

#include "resident_api.h"
extern s32 g_SgFrameCount;

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

#define REELS_ICE_SHAPE 12
#define REELS_WATER_DROP_SHAPE 16
#define REELS_WATER_MIST_SHAPE 17
#include "reels_ice_water_particles.inc.c"
