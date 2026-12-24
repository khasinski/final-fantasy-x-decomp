#include "blur_track.h"
#ifndef FFX_MODEL_PARTICLE_SCENE_H
#define FFX_MODEL_PARTICLE_SCENE_H

#include "particle_emit_types.h"
#include "particle_shake.h"
#include "p8_effects.h"
#include "p8_motion.h"
#include "mdc_draw.h"
#include "vu0.h"

typedef struct {
    float min[4];
    float max[4];
} ModelParticleBounds;

typedef struct ParticleModel ParticleModel;
typedef void (*ParticleModelUpdate)(ParticleModel *);

struct ParticleModel {
    u8 pad00[0x60];
    float modelScale[4];
    u8 pad70[0x10];
    float matrix[4][4];
    float pitch;
    float heading;
    u8 padC8[8];
    float position[4];
    float scale[4];
    u8 padF0[0x10];
    ParticleModelUpdate onEvent;
    ParticleModelUpdate update;
    u8 pad108[0x10];
    s32 frame;
    u8 pad11C[4];
    union {
        void *ptr;
        s32 value;
    } arg;
    u16 flags;
    u8 mode, pad127[9];
};

/* The model is the first member so the model pool can operate on a path.
 * Adjacent paths are 0x190 bytes apart in both scene layouts. */
typedef struct {
    ParticleModel model;
    float control[4][4];
    float initialPosition[4];
    float progress;
    float step;
    s32 remaining;
    u8 pad18C[4];
} BeamPath;

typedef struct {
    s32 unused, count;
} ParticleObjectConfig;

typedef struct {
    P8Motion motion;
    float matrix[16];
    float velocity[4], acceleration[4];
    float rotation[4], position[4], scale[4];
    float angle, angularVelocity, startRadius, endRadius;
    s32 remaining, delay, slowRotation, mode, finished;
    u8 padD4[12];
} ParticleTarget;

/* Scenes 09607 and 09656 share this layout. */
typedef struct {
    ParticleModel startModel;
    u8 pad130[0x390];
    ParticleModel groundModel;
    ParticleModel sourceModel;
    ParticleModel burstModel;
    u8 pad850[0x130];
    ParticleModel model;
    u8 padAB0[0x130];
    ParticleModel targetModels[24]; /* Three staggered instances per target. */
    ParticleModel pair[2];
    u8 transform[0x30];
    float sourceCopy[4];
    float facing[4];
    float source[4];
    float start[4];
    float ground[4];
    float origin[4];
    float offsetPoint[4];
    float sourceVelocity[4];
    float sourceAcceleration[4];
    ModelParticleBounds bounds;
    BeamPath beams[2];
    Emitter emitter;
    u8 pad3668[0x8];
    ColorTrack colors[2];
    BlurTrack phaseBlur;
    BlurTrack beamBlur;
    BlurTrack impactBlur;
    ParticleShake shakes[2];
    u8 pad3864[0xC];
    u8 effect[0x10];
    u8 pad3880[0x80];
    Burst impact;
    u8 pad3A28[0x18];
    Burst burst;
    u8 pad3B68[0x18];
    OverlayDraw draw;
    P8Task *updateTask;
    float heading;
    int finished;
} ParticleScene9607;

typedef struct {
    u8 pad00[0x4C0];
    ParticleModel model;
    u8 pad5F0[0x130];
    ParticleModel originModel;
    ParticleModel items[8];
    u8 pad11D0[0x260];
    float transform[4][4];
    float facing[4];
    float front[4];
    float groundCopy[4];
    float ground[4];
    float origin[4];
    float offsetPoint[4];
    u8 pad14D0[0x10];
    float rear[4];
    u8 pad14F0[0x20];
    ModelParticleBounds bounds;
    u8 pad1530[0x320];
    ParticleTarget targets[8];
    u8 pad1F50[0x30];
    Emitter emitter;
    u8 pad2728[0x3A8];
    ColorTrack colors[2];
    u8 pad2C10[0x54];
    ParticleShake shakes[8];
    u8 pad2DE4[0xC];
    u8 effect[0x10];
    u8 pad2E00[0x30];
    P8Fade fade;                /* 0x2E30 */
    u8 pad2E70[0x10];
    Burst impact;
    u8 pad2FA8[0x18];
    Burst burst;
    u8 pad30E8[0x18];
    OverlayDraw draw;
    P8Task *targetTask;
    P8Task *updateTask;
    float heading;
    int finished;
    int acknowledged;
} ParticleScene9649;

typedef struct {
    float acceleration[4], velocity[4];
    int remaining;
} ParticleModelMotion;

typedef struct ParticleImpactModel ParticleImpactModel;
struct ParticleImpactModel {
    ParticleModel model;
    u8 pad130[0x230];
    float target[4];
    u8 pad370[0x10];
    void *resources;
    s32 state;
    void (*callback)(ParticleImpactModel *);
    u8 pad38C[8];
    s32 field394, field398;
    u16 flags;
    u8 pad39E[2];
};

/* Two adjacent 0x40-byte work areas passed to the scalar interpolation routine. */
typedef struct {
    u8 data[0x40];
} ParticleTransition;

typedef struct {
    ParticleModel items[10];
    float transform[4][4];
    float facing[4];
    float front[4];
    float groundCopy[4];
    float ground[4];
    float origin[4];
    float offsetPoint[4];
    float launchPoint[4];
    float rear[4];
    float velocity[4], acceleration[4];
    ModelParticleBounds bounds;
    BeamPath beams[2];
    ParticleTarget targets[8];
    ParticleModelMotion motion;
    u8 pad1724[12];
    Emitter emitter;
    u8 pad1ED8[8];
    ParticleImpactModel impactModel;
    ColorTrack colors[2];
    BlurTrack phaseBlur;
    BlurTrack beamBlur;
    BlurTrack impactBlur;
    ParticleShake shakes[8];
    u8 pad2594[12];
    ParticleTransition transitions[2];
    u8 pad2620[0x20];
    Burst impact;
    u8 pad2768[0x18];
    Burst burst;
    u8 pad28A8[0x18];
    OverlayDraw draw;
    P8Task *targetTask;
    P8Task *updateTask;
    float heading;
    int finished;
    int acknowledged;
} ParticleScene9351;

static inline void BindSecondBeamModel(ParticleModel *model, ParticleModelUpdate update)
{
    /* DEBT(REG): Keep the second joint index in v1 while storing the callback. Only 09351 needs it: v0 still holds the result of
     * particle_mgr_start there. 09607 returns that result and has plain stores. */
    register s32 joint __asm__("$3") = 0x37;
    model->update = update;
    model->arg.value = joint;
}

static inline void SetImpactShake(ParticleShake *shake)
{
    shake->curve[0][0] = 1.5f;
    shake->curve[0][1] = 0.0f;
    shake->curve[0][2] = 1.0f;
    shake->curve[1][0] = 1.5f;
    shake->curve[1][1] = 0.0f;
    shake->curve[1][2] = 1.0f;
    shake->delay = 124;
    shake->flags |= 3;
}

static inline void SetImpactBurst(Burst *impact, int timer)
{
    impact->color[0] = 0x80;
    impact->color[1] = 0x80;
    impact->color[2] = 0x80;
    impact->color[3] = 0x40;
    impact->mode = 4;
    impact->timer = timer;
    impact->scale = 0.05f;
    impact->phase = 0;
    impact->start = 0.0f;
    impact->end = 0.0f;
}

static inline void RestoreParticleSource(ParticleScene9607 *scene)
{
    MMI_COPY_VEC_A3(scene->sourceCopy, scene->source);
}

#endif
