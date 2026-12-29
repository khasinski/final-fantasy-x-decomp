#include "shared/draw/blur/blur_track.h"
#ifndef FFX_PARTICLE_PART_SCENE_H
#define FFX_PARTICLE_PART_SCENE_H

#include "shared/particle/particle_shake.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/draw/blur/zoom_blur.h"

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
    u8 yunaBasis[0x30];               /* 0x14B0: with yunaTranslation the matrix of Yuna */
    float yunaTranslation[4];         /* 0x14E0 */
    u8 ifritBasis[0x30];              /* 0x14F0: with ifritTranslation the matrix of Ifrit */
    float ifritTranslation[4];        /* 0x1520 */
    float yunaAngles[4], yunaPosition[4], ifritAngles[4], ifritPosition[4]; /* 0x1530 */
    float yunaStart[4];               /* 0x1570: where Yuna stood at the start */
    float eruption[4];                /* 0x1580: yunaStart plus (0, 0, -5) turned by the yaw */
    BlurTrack blurs[2];
    ParticleShake shakes[2];
    u8 pad1628[8];
    u8 fadeWork[0x90];                /* 0x1630: P8Fade */
    u8 zoomWork[0x140];               /* 0x16C0: ScreenProjection */
    u8 eruptionSound[0x40];           /* 0x1800: P8SoundSequence */
    float yaw;
    float liftVelocity, phase;
    int finished;
} PartScene9348;

/* Work area of the Dark Ifrit summoning (09612). The field names are guessed from their use. */
typedef struct {
    ParticleParts parts;
    float matrix[4][4];               /* 0x14B0: of Ifrit, the last row is the position */
    float angles[4];                  /* 0x14F0 */
    float position[4];                /* 0x1500 */
    float origin[4];                  /* 0x1510: where the caster stands */
    float eruption[4];                /* 0x1520: origin plus (0, 0, -5) turned by the yaw */
    BlurTrack blurs[2];
    ParticleShake shakes[2];
    u8 pad15C8[8];
    P8Fade fade;                      /* 0x15D0 */
    u8 pad1610[0x70];
    Burst impact;                     /* 0x1680 */
    u8 pad17A8[0x18];
    P8SoundSequence sound;            /* 0x17C0 */
    u8 pad17F4[0x0C];
    float yaw;                        /* 0x1800 */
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
