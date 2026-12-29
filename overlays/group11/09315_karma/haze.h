#ifndef FFX_09315_HAZE_SCENE_H
#define FFX_09315_HAZE_SCENE_H

#include "ffx/oef2.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/trail/seeded_trail.h"

typedef struct {
    P8Vec control[4];
    P8PObj impact;            /* 0x040 */
    SeededTrail trail;        /* 0x170 */
    int remaining;            /* 0x3C0 */
    int unk3C4;
    u8 pad3C8[8];
} HazeParticle;

typedef struct {
    HazeParticle particles[8];
    P8Fade fades[2];          /* 0x1E80 */
    u8 attachment[0x40];      /* 0x1F00 */
    float yaw;
    int spawnDelay;
    int pending;
    int finished;
} HazeScene;

extern HazeScene *g_scene_work;
extern P8PppMgr g_particle_mgr;
extern Oef2Hdr g_effect_oef2_data;

#include "shared/battle/effect_api.h"
void karma_trail_anchor_bone24_cb(HazeParticle *);

#endif
