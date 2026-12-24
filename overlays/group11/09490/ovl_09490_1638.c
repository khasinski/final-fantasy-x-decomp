#include "trail_scene.h"
#include "animated_particle_slot.h"

#include "ovl_resident.h"
extern s32 g_SgFrameCount;

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

#define REELS_ICE_SHAPE 10
#define REELS_WATER_DROP_SHAPE 14
#define REELS_WATER_MIST_SHAPE 15
#include "../../reels_ice_water_particles.inc.c"
