#ifndef FFX_09438_SCENE_H
#define FFX_09438_SCENE_H

#include "shared/script/effect_script.h"
#include "shared/particle/particle_emit_types.h"
#include "shared/battle/effect_types.h"

typedef struct {
    u8 pad00[0x54];
    int target;
    u8 pad58[8];
} SceneEffect;

typedef struct {
    P8PObj object;
    u8 pad130[0x980];
    float matrix[16]; /* The final four lanes hold the translated position. */
    float rot[4], pos[4], vel[4], acc[4];
    float origin[4], target[4], returnPoint[4];
    ColorTrack color;
    SceneEffect effect;
    u8 attachment[0x40];
    float yaw;
    int moveFrames, characterKey, flightFrames, ready;
} SceneWork_09438;

extern SceneWork_09438 *g_scene_work;
extern P8PppMgr g_particle_mgr;
extern u8 *g_ppp_packet_buf;

P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void effect_task_free(P8Task *);

#endif
