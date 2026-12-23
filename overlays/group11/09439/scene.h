#ifndef FFX_09439_SCENE_H
#define FFX_09439_SCENE_H

#include "p8_types.h"
#include "particle_emit_types.h"
#include "target_track.h"

typedef struct {
    P8PObj objects[14];
    float origin[4];
    u8 pad10B0[0x10];
    ColorTrack color;
    TargetTrack targets[8];
    P8EffectTrack tracks[2];
    u8 attachment[0x40];
    u8 targetAttachments[8][0x40];
    float yaw;
    u8 pad15A4[4];
    int characterKey, ready;
} SceneWork_09439;
typedef SceneWork_09439 SceneWork;

extern SceneWork_09439 *D_01B081A0;
extern P8PppMgr D_01B080D8;
extern u8 *D_01B0811C;

void dragon_fang_script_task(P8Task *);
void dragon_fang_particle_task(P8Task *);

#endif
