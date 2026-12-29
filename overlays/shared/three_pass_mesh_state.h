#ifndef FFX_THREE_PASS_MESH_STATE_H
#define FFX_THREE_PASS_MESH_STATE_H

#include "shared/draw/blur/blur_track.h"
#include "shared/character/mesh_pose.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/particle_emit_types.h"
#include "shared/particle/particle_shake.h"

typedef struct {
    int finalWeight, overlayWeight;
    int stage, remaining;
} MeshBlend;

typedef float MeshPassVector[4] __attribute__((aligned(16)));

typedef struct {
    struct {
        struct {
            MeshPassVector axis;
            MeshPassVector reflection;
            MeshPassVector overlay;
        } vectors;
    } rotation;
    MeshPassVector uv[20][96];
    MeshPassVector modelRotation;
    MeshPassVector modelPosition;
} ThreePassMeshState;

typedef struct {
    P8PObj objects[7];
    P8Mtx transforms[4];       /* 0x850, translation in row 3 */
    MeshPose poses[4];
    P8Vec origin, emissionPosition, restorePosition;
    ThreePassMeshState mesh;   /* 0xA00 */
    ColorTrack flash;
    u8 pad82F0[0xA0];
    BlurTrack blur;
    u8 pad83AC[0x1C];
    ParticleShake shake;
    u8 pad83F8[0x38];
    P8Fade fades[2];
    u8 pad84B0[0x10];
    Burst burst;
    u8 pad85E8[0x18];
    P8Task *meshTask, *drawTask;
    float heading;
    u8 pad860C[8];
    MeshBlend blend;
    int emissionFrames, restorePose, finished;
} MeshEffect09206;

typedef struct {
    P8PObj objects[7];
    P8Mtx transforms[3];
    MeshPose poses[3];
    P8Vec origin, emissionPosition, restorePosition;
    /* 09630_36e8.c still writes .values[0..11]; once updated, use ThreePassMeshState here too. */
    struct {
        union {
            struct {
                MeshPassVector axis;
                MeshPassVector reflection;
                MeshPassVector overlay;
            } vectors;
            float values[12];
        } rotation;
        MeshPassVector uv[20][96];
        MeshPassVector modelRotation;
        MeshPassVector modelPosition;
    } mesh;                     /* 0x9A0 */
    ColorTrack flash;
    u8 pad8290[0xA0];
    BlurTrack blur;
    u8 pad834C[0x1C];
    ParticleShake shake;
    u8 pad8398[0x38];
    P8Fade fades[2];
    u8 pad8450[0x30];
    Burst burst;
    u8 pad85A8[0x18];
    P8Task *meshTask, *drawTask;
    float heading;
    u8 pad85CC[8];
    MeshBlend blend;
    int emissionFrames, restorePose, finished;
} MeshEffect09630;

#endif
