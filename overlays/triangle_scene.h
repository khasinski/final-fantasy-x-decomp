#ifndef FFX_09475_TRIANGLE_SCENE_H
#define FFX_09475_TRIANGLE_SCENE_H

#include "shared/battle/effect_types.h"
#include "triangle_selection.h"

enum { TRIANGLE_HOLD_FRAMES = 40, TRIANGLE_FADE_FRAMES = 20 };

typedef struct {
    P8PObj actors[6];
    Matrix model;
    Matrix matrices[3];
    Vec origin;
    Vec a[3], b[3], c[3];
    u8 pad8C0[0x3C0];
    u8 attachment[0x40];
    P8Task *modelTask;
    P8Task *triangleTask;
    u8 padCC8[8];
    Selected selected[3];
    u8 padD60[4];
    float yaw;
    float angle;
    s32 holdFrames;
    s32 fadeFrames;
    s32 ready;
} TriangleScene;

extern MdcHdr *g_caster_prop_mdc;
extern MdcHdr *g_embedded_knife_mdc;
extern TriangleScene *g_scene;
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void effect_task_free(P8Task *);
void kozuka_script_task(P8Task *);
void kozuka_particle_task(P8Task *);
void kozuka_draw_embedded_knife(Matrix model);
void kozuka_embedded_knives_task(P8Task *);
void kozuka_impact_track_cb(P8PObj *);

#endif
