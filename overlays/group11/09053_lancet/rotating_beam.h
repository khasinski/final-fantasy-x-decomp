#ifndef FFX_09053_ROTATING_BEAM_H
#define FFX_09053_ROTATING_BEAM_H

#include "shared/particle/trail/animated_trail.h"

typedef float Matrix[4][4];
typedef struct {
    ShapePlayer player;
    u8 pad0C[4];
    float position[4];
    ShapeColor color;
    float scale;
    u8 pad28[8];
    AnimatedTrail trail;
    float angle;
    u8 pad264[12];
} BeamSegment;
typedef struct {
    Matrix transform;
    float start[4], end[4], origin[4];
    BeamSegment segments[4];
    int unkA30, unkA34, timer;
} Beam;

extern Beam *g_beam;

#endif
