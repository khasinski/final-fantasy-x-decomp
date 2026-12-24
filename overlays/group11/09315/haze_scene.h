#ifndef FFX_09315_HAZE_SCENE_H
#define FFX_09315_HAZE_SCENE_H

#include "ffx/oef2.h"
#include "p8_effects.h"
#include "seeded_trail.h"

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

P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void effect_task_free(P8Task *);
void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
void karma_trail_anchor_bone24_cb(HazeParticle *);

#endif
