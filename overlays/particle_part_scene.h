#include "blur_track.h"
#ifndef FFX_PARTICLE_PART_SCENE_H
#define FFX_PARTICLE_PART_SCENE_H

#include "particle_shake.h"
#include "p8_types.h"

typedef struct {
    u8 pad00[0x28];
    int state;
    u8 pad2C[4];
} ParticlePart;

typedef struct {
    P8PObj objects[8];
    PartCallback firstCallbacks[48];  /* 0x980, active indices 22..47 */
    PartCallback secondCallbacks[31]; /* 0xA40, active indices 4..30 */
    u8 padABC[4];
    ParticlePart first[26];           /* 0xAC0 */
    ParticlePart second[27];          /* 0xFA0 */
} ParticleParts;

typedef struct {
    ParticleParts parts;
    u8 buf14B0[0x30];
    float vec14E0[4];
    u8 buf14F0[0x30];
    float vec1520[4], vec1530[4], vec1540[4], vec1550[4];
    float vec1560[4], vec1570[4], vec1580[4];
    BlurTrack blurs[2];
    ParticleShake shakes[2];
    u8 pad1628[8];
    u8 buf1630[0x90];
    u8 buf16C0[0x140];
    u8 buf1800[0x40];
    float f1840;
    float liftVelocity, phase;
    int finished;
} PartScene9348;

typedef struct {
    ParticleParts parts;
    u8 buf14B0[0x30];
    float vec14E0[4], vec14F0[4];
    float vec1500[4], vec1510[4], vec1520[4];
    BlurTrack blurs[2];
    ParticleShake shakes[2];
    u8 pad15C8[8];
    u8 buf15D0[0xB0];
    u8 buf1680[0x140];
    u8 buf17C0[0x40];
    float f1800;
    int w1804;
    float phase;
    int finished;
} PartScene9612;

static inline void SetPartShake(ParticleShake *shake)
{
    shake->curve[0][0] = 4.0f;
    shake->curve[0][1] = 2.0f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 2.0f;
    shake->curve[1][2] = 0.0f;
    shake->flags |= 3;
}

#endif
