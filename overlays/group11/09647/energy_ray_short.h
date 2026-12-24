#ifndef OVL_09647_ENERGY_RAY_SHORT_H
#define OVL_09647_ENERGY_RAY_SHORT_H

#include "ego_init.h"
#include "ego_look_ang.h"
#include "ego_screen_blur.h"
#include "model_light_fade.h"
#include "trail_effect.h"

/* The battle camera of the effect: it stands at `eye` and looks at `target`, or both follow `frame`. */
typedef struct EgoCamera {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 eye;              /* 0x020 */
    EgoStdMat frame;            /* 0x030 */
    EgoVec framePosition;       /* 0x180 */
    EgoVec frameScale;          /* 0x1B0 */
    EgoIVec frameRotation;      /* 0x1E0 */
    EgoVec eyeOffset;           /* 0x210 eye relative to `frame` */
    EgoVec *target;             /* 0x240 */
    u8 pad244[0x0C];
    EgoFloat4 targetPoint;      /* 0x250 */
    int id;                     /* 0x260 of the battle camera */
    u8 flags;                   /* 0x264 bit 0: `eye` and `target` are used, bit 1: `targetPoint` instead of `target` */
} EgoCamera;

/* State of the scene. The full version of the effect (09194) has particles and a jump of the caster too. */
typedef struct {
    EgoTask task;
    float time;                 /* 0x018 */
    u8 state;                   /* 0x01C */
    u8 pad1D[3];
    EgoLookAng casterLook;      /* 0x020 turns the caster to the targets */
    EgoLookAng look;            /* 0x080 */
    EgoVec beamScale;           /* 0x0E0 */
    EgoIVec beamRotation;       /* 0x110 */
    EgoStdMat beamTransform;    /* 0x140 */
    u8 pad290[0x100];
    EgoVec glowScale;           /* 0x390 */
    EgoStdMat glowTransform;    /* 0x3C0 */
    u8 pad510[0x100];
    EgoFloat4 casterVelocity;   /* 0x610 set, but only 09194 moves the caster with it */
    u8 beam[1];                 /* 0x620 */
} EnergyRayScene;

/* The beam with its two tasks (the object of scene_54a0.inc.c). */
typedef struct {
    u8 pad0000[0x400];
    EgoTask damageTask;         /* 0x0400 */
    EgoTask motionTask;         /* 0x0418 */
    TrailAttachment emitter;    /* 0x0430 end points of the beam in the last frames */
    TrailEffect laser;          /* 0x0540 */
    u8 pad0EA0[0x1AE0];
    EgoVec scale;               /* 0x2980 */
    EgoIVec rotation;           /* 0x29B0 */
    EgoStdMat transform;        /* 0x29E0 */
    int spin[3];                /* 0x2B30 added to `rotation` every frame */
    u8 pad2B3C[4];
    int state;                  /* 0x2B40 */
    u8 pad2B44[0x0C];
    float time;                 /* 0x2B50 since the beam has faded out */
} EnergyRayBeam;

extern void EgoLookAng_init(EgoLookAngInit *);
extern void EgdBlur_init(EgdBlurInit *);
extern void EgoBgVal_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoCamera_init(void *);
extern void EgoCamera_free(void *);
extern void EgoLzr_free(void *);

static __inline__ void ego_look_ang_init(EgoLookAng *look, EgoIVec *rotation, EgoVec *to, EgoVec *from)
{
    EgoLookAngInit m;
    m.obj = look;
    m.parent = &rotation->node;
    m.target = to;
    m.origin = from;
    EgoLookAng_init(&m);
}

static __inline__ void ego_lzr_free(TrailEffect *laser)
{
    TrailEffect *m = laser;
    EgoLzr_free(&m);
}

static __inline__ void ego_camera_free(EgoCamera *camera)
{
    EgoCamera *m = camera;
    EgoCamera_free(&m);
}

static __inline__ void ego_blur_init(EgdBlur *blur, EgoNode *parent)
{
    EgdBlurInit m;
    m.blur = blur;
    m.parent = parent;
    EgdBlur_init(&m);
}

static __inline__ void ego_bg_val_init(ModelLight *light, EgoNode *parent)
{
    ModelLightInit m;
    m.object = light;
    m.parent = parent;
    EgoBgVal_init(&m);
}

static __inline__ void ego_bg_val_start_fade(ModelLight *light, s32 mode, float rate)
{
    LightFadeSetup m;
    m.object = light;
    m.mode = mode;
    m.rate = rate;
    EgoBgVal_start_fade(&m);
}

static __inline__ void ego_bg_val_start_fade_with_threshold(ModelLight *light, s32 mode, float rate, float endThreshold)
{
    LightFadeWithThreshold m;
    m.fade.object = light;
    m.fade.mode = mode;
    m.fade.rate = rate;
    m.endThreshold = endThreshold;
    EgoBgVal_start_fade_with_threshold(&m);
}

#endif
