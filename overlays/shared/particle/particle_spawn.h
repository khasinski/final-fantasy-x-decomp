#ifndef FFX_PARTICLE_SPAWN_H
#define FFX_PARTICLE_SPAWN_H

#include "shared/battle/effect_types.h"

/* Scenes that only start particle objects from a table: 09682, 09732 and 09733. The field names are guessed from
 * their use. */

/* One entry of the table; the object with the same index is started. */
typedef struct {
    P8Vec position;             /* 0x00 */
    float speed;                /* 0x10 */
    float yaw;                  /* 0x14 */
    int resource;               /* 0x18: index of the particle resource */
    int unused;                 /* 0x1C */
} ParticleSpawn;

/* Work area with one object: 09682 and 09732 */
typedef struct {
    P8PObj particles[1];        /* 0x000 */
    int done;                   /* 0x130 */
} ParticleSpawnScene;

/* Work area with three objects: 09733 */
typedef struct {
    P8PObj particles[3];        /* 0x000 */
    int done;                   /* 0x390 */
} ParticleSpawnScene3;

#if defined(__R5900__)
typedef char ParticleSpawnLayout[
    sizeof(ParticleSpawn) == 0x20 && offsetof(ParticleSpawnScene, done) == 0x130 &&
    offsetof(ParticleSpawnScene3, done) == 0x390 ? 1 : -1];
#endif

#endif
