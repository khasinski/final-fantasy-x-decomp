#ifndef FFX_09224_FLIGHT_H
#define FFX_09224_FLIGHT_H

#include "particle_flight.h"

typedef struct {
    ShapePlayer animation;
    EffectVec pos;
    float velocity[3], rotZ;
    float scale, zOffset;
    int life, colorDuration, colorFrame;
    ShapeColor startColor, endColor;
    int active;
    u16 flags;
    u8 pad52[0xE];
} FlightParticle;

extern P8PppMgr g_particle_mgr;
extern P8PObj g_particles[];
void particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
void shape_player_init(ShapePlayer *, ShapeAnimation *);
void shape_projectile_start(Flight *, float);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

#endif
