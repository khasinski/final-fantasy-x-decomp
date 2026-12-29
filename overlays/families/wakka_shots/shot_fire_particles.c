#include "shared/battle/overdrive/shot_scene_resources.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "ffx/oef2.h"

#include "shared/battle/resident_api.h"
extern u32 g_SgFrameCount;
extern Oef2Hdr g_effect_oef2_data;

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

#define REELS_FIRE_SHAPE 8
#include "families/wakka_overdrive/reels_fire_particles.inc.c"
