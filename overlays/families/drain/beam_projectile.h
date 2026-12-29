#ifndef FFX_BEAM_PROJECTILE_H
#define FFX_BEAM_PROJECTILE_H

#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/particle/trail/animated_trail.h"
#include "shared/particle/particle_config.h"

/* Shared by the launch, flight and impact tasks in 09176-09178. */
typedef struct {
    P8PObj projectile;
    P8PObj impact;          /* 0x130 */
    AnimatedTrail trail;    /* 0x260 */
    u8 attachment[0x40];    /* 0x490 */
    P8Vec control[4];       /* 0x4D0 */
    float t, dt;
    int target;             /* 0x518 */
    int flightFrames;
    int launchDelay;
    int flightDelay;
} BeamWork;

extern P8PppMgr g_ovl_mgr;
extern void particle_apply_damage(P8PObj *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern struct ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

#endif
