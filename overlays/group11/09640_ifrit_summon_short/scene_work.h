#ifndef OVL_09640_ROCK_SWIRL_H
#define OVL_09640_ROCK_SWIRL_H

#include "shared/draw/blur/blur_track.h"
#include "shared/motion/effect_motion_types.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_shake.h"
#include "shared/draw/screen/screen_projection.h"

/* Work memory of the scene. The models of the target and of the caster follow the two matrices. */
typedef struct {
    u8 pad000[0x260];
    P8PObj burst;                   /* 0x260 */
    EffectVec targetMatrix[4];      /* 0x390 the last row is the position */
    EffectVec casterMatrix[4];      /* 0x3D0 */
    EffectVec targetRotation;       /* 0x410 */
    EffectVec targetPosition;       /* 0x420 */
    EffectVec casterRotation;       /* 0x430 */
    EffectVec casterPosition;       /* 0x440 */
    EffectVec targetStart;          /* 0x450 where the target stood when the scene began */
    EffectVec targetOffsetPosition; /* 0x460 targetPosition, moved by -5 along the z axis of the target */
    u8 pad470[0x1C];
    BlurTrack blur;                 /* 0x48C */
    u8 pad4A8[0x30];
    ParticleShake shake;            /* 0x4D8 */
    u8 pad508[0x08];
    P8Fade darken;                  /* 0x510 */
    P8Fade brighten;                /* 0x550 */
    u8 pad590[0x30];
    ScreenProjection zoomBlur;      /* 0x5C0 */
    u8 pad700[0x40];
    float targetYaw;                /* 0x740 */
    u8 pad744[0x08];
    int scriptDone;                 /* 0x74C */
} RockSwirlScene;

extern RockSwirlScene *g_scene_work;

#endif
