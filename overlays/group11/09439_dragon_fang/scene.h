#ifndef FFX_09439_SCENE_H
#define FFX_09439_SCENE_H

#include "shared/battle/effect_types.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_emit_types.h"
#include "families/bushido/target_track.h"

typedef struct {
    P8PObj objects[14];
    float origin[4];
    u8 pad10B0[0x10];
    ColorTrack color;
    TargetTrack targets[8];
    P8Fade tracks[2];
    u8 attachment[0x40];
    u8 targetAttachments[8][0x40];
    float yaw;
    u8 pad15A4[4];
    int characterKey, ready;
} SceneWork_09439;
typedef SceneWork_09439 SceneWork;

extern SceneWork_09439 *g_scene_work;
extern P8PppMgr g_particle_mgr;
extern u8 *g_ppp_packet_buf;

void dragon_fang_script_task(P8Task *);
void dragon_fang_particle_task(P8Task *);

#endif
