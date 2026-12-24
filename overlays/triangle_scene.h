#ifndef FFX_09475_TRIANGLE_SCENE_H
#define FFX_09475_TRIANGLE_SCENE_H

#include "triangle_selection.h"

typedef struct {
    u8 pad00[0x18];
    u8 unk18;
} SceneTask;

enum { TRIANGLE_HOLD_FRAMES = 40, TRIANGLE_FADE_FRAMES = 20 };

typedef struct TriangleActor {
    u8 pad00[0xC4];
    float yaw;
    u8 padC8[8];
    Vec position;
    float unkE0;
    u8 padE4[4];
    float unkE8;
    u8 padEC[0x18];
    void (*update)(struct TriangleActor *);
    u8 pad108[8];
    void *attachment;
    u8 pad114[0xC];
    s32 selectionIndex;
    u8 pad124[0xC];
} TriangleActor;

typedef struct {
    TriangleActor actors[6];
    Matrix model;
    Matrix matrices[3];
    Vec origin;
    Vec a[3], b[3], c[3];
    u8 pad8C0[0x3C0];
    u8 attachment[0x40];
    SceneTask *modelTask;
    SceneTask *triangleTask;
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
SceneTask *effect_task_alloc(void (*callback)(SceneTask *));
void effect_task_enqueue(SceneTask *);
void effect_task_free(SceneTask *);
void kozuka_script_task(SceneTask *);
void kozuka_particle_task(SceneTask *);
void kozuka_draw_embedded_knife(Matrix model);
void kozuka_embedded_knives_task(SceneTask *);
void kozuka_impact_track_cb(TriangleActor *);

#endif
