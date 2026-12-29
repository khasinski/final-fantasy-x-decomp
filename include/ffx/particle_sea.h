#ifndef FFX_PARTICLE_SEA_H
#define FFX_PARTICLE_SEA_H

#include "ffx/particle_light.h"
#include "ffx/particle_sim.h"

typedef struct YanagiScroll {
    float offset, velocity, acceleration;
} YanagiScroll;

/* Property block 2 of the tiled water surface. Map 565 supplies the
 * world matrix and reads both scroll offsets for the following instance. */
typedef struct YanagiGridWork {
    Vec4 matrix[4];
    Vec4 translation;
    Vec4 rotation;
    Vec4 scrollStep;
    Vec4 phaseXZ;
    Vec4 phaseX;
    Vec4 minimum;
    Vec4 maximum;
    float width, depth;
    YanagiScroll u, v;
    T6_LtPt *vertices;
    u16 *xPhase, *zPhase;
    struct YanagiGridKey *key;
    ParticleTextureCursor animation;
    u8 waves;
    u8 overrideScroll, useMatrix;
} YanagiGridWork;

/* The simulated surface stores the same scroll records after its handle. */
typedef struct YanagiSimulationWork {
    R2ObjA8 *simulation;
    YanagiScroll u, v;
    struct SimulationEvent *event;
} YanagiSimulationWork;

#endif
