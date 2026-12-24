#ifndef FFX_09115_SCRIPT_H
#define FFX_09115_SCRIPT_H

#include "p6_overlay.h"

typedef struct OrbitNode {
    EgoNode node;
    u8 pad1C[4];
    float origin[4];
    float axisX[4];
    float axisY[4];
} OrbitNode;

typedef struct {
    OrbitNode *basis;
    float *point;
    float angle;
} OrbitCommand;

typedef struct OrbitInitCommand {
    OrbitNode *node;
    EgoNode *parent;
    const float *end;
    const float *start;
} OrbitInitCommand;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    float point[4];
    OrbitNode *basis;
    float progress, step, multiplier;
} OrbitFollower;

typedef struct {
    OrbitFollower *node;
    EgoNode *parent;
    OrbitNode *basis;
} AttachFollower;

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[12];
    float previousProgress, scale;
    s32 frames, ticks, pairIndex;
} OrbitWork;

typedef struct {
    EgoTask *self;
    OrbitWork *work;
} OrbitTask;

typedef union {
    void *p;
    s32 i;
    float f;
    s16 h[2];
    u8 b[4];
} Word;

extern OrbitNode g_orbit_circle;
extern OrbitWork g_orbit_streams_work;

void aerospark_orbit_streams_task(OrbitTask *task);
void aerospark_orbit_streams_start(OrbitWork *work, const float *end, const float *start);
void EgoCirPos_init(AttachFollower *);
void EgoCirLine_init(OrbitInitCommand *command);
void EgoCirLine_eval_point(OrbitCommand *command);

#endif
