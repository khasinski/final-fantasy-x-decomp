#ifndef FFX_09062_SCENE_H
#define FFX_09062_SCENE_H

#include "shared/particle/particle_projectile.h"

typedef struct {
    float spin[4];               /* 0x00 */
    float velocity[4];           /* 0x10 */
    ParticleProjectile *flight;  /* 0x20 */
    float accY;                  /* 0x24 */
    float gravity;
    float floorY;
    float drag;
    float bounce;
    float jitter;
    int fadeFrames;              /* 0x3C zero marks a free slot */
    int state;                   /* 0x40 first bounce starts the fade */
    u8 pad44[0x0C];
} BouncingCoin;

/* The hit callback uses the flight index to select the corresponding slot. */
typedef struct {
    u8 particleHeap[0x40000];
    u8 packets[0x100000];        /* 0x40000 */
    CoinEffect coins[24];        /* 0x140000 */
    BouncingCoin bouncing[24];  /* 0x147680 */
} SpareChangeScene;

extern CoinEffect *g_coins;
extern BouncingCoin *g_bouncing_coins;
extern P8PppMgr g_particle_mgr;

#if defined(__R5900__)
typedef char SpareChangeSceneLayout[
    sizeof(CoinEffect) == 0x4F0 &&
    offsetof(CoinEffect, spin) == 0x4D0 &&
    offsetof(ParticleProjectile, index) == 0x398 &&
    sizeof(BouncingCoin) == 0x50 &&
    offsetof(BouncingCoin, flight) == 0x20 &&
    offsetof(BouncingCoin, fadeFrames) == 0x3C &&
    offsetof(SpareChangeScene, packets) == 0x40000 &&
    offsetof(SpareChangeScene, coins) == 0x140000 &&
    offsetof(SpareChangeScene, bouncing) == 0x147680 &&
    sizeof(SpareChangeScene) == 0x147E00 ? 1 : -1];
#endif

#endif
