#include "shared/battle/overdrive/shot_scene_resources.h"
#include "shared/particle/animated/animated_particle_slot.h"

#include "shared/battle/resident_api.h"
extern s32 g_SgFrameCount;

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

#define REELS_ICE_SHAPE 10
#define REELS_WATER_DROP_SHAPE 14
#define REELS_WATER_MIST_SHAPE 15
#include "families/wakka_overdrive/reels_ice_water_particles.inc.c"
