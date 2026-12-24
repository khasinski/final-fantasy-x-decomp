#include "trail_scene.h"
#include "animated_particle_slot.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
extern u32 g_SgFrameCount;
extern Oef2Hdr g_effect_oef2_data;

extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

#define REELS_FIRE_SHAPE 8
#include "../../reels_fire_particles.inc.c"
