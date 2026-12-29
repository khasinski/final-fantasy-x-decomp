#ifndef FFX_SCENE_09642_H
#define FFX_SCENE_09642_H

#include "shared/draw/blur/blur_track.h"
#include "shared/character/mesh_pose.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_emit_types.h"

typedef struct {
    P8PObj objects[7];
    P8Mtx transforms[3];
    MeshPose poses[3];
    P8Vec origin, emissionPosition, restorePosition;
    ColorTrack flash;         /* 0x9A0 */
    u8 padA40[0xA0];
    BlurTrack blur;
    u8 padAFC[0x84];
    P8Fade fades[2];
    Burst burst;              /* 0xC00 */
    u8 padD28[0x20];
    float heading;
    u8 padD4C[0x18];
    int emissionFrames, wD68, finished;
} Scene9642;

#endif
