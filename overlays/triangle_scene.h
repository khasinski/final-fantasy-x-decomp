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

extern MdcHdr *D_01B0A074;
extern MdcHdr *D_01B0A078;
extern TriangleScene *D_01B0A068;
SceneTask *effect_task_alloc(void (*callback)(SceneTask *));
void effect_task_enqueue(SceneTask *);
void effect_task_free(SceneTask *);
void func_01B015D0(SceneTask *);
void func_01B01698(SceneTask *);
void func_01B02AF8(Matrix model);
void func_01B02C60(SceneTask *);
void func_01B03110(TriangleActor *);

#endif
