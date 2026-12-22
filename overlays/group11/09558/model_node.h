#ifndef FFX_09558_MODEL_NODE_H
#define FFX_09558_MODEL_NODE_H

#include "p6_overlay.h"
#include "p6_attach.h"
#include "p6_visit.h"
#include "ffx/mdc_model.h"
#include "ffx/model_draw_types.h"

/* These two callbacks use packed color and UV fields in the MDC request. */
typedef struct {
    s32 flags;
    void *packetStart;
    u16 drawId, pad0A;
    u32 x0C;
    s32 u, v;
    u32 color, x1C;
    void *matrix, *lightColors, *lightPositions, *localMatrix;
    u32 pad30;
    u8 *packet;
    void *points, *x3C;
    u32 x40, x44, x48;
    u8 baseLevel, lightLevel;
    u8 pad4E[0x22];
} __attribute__((aligned(8))) NodeDrawRequest;

static __inline__ OpMdDrawReq *nodeRequest(NodeDrawRequest *pkt)
{
    return (OpMdDrawReq *)pkt;
}

typedef struct {
    P6Node node;
    u8 pad1C[0x38];
    s32 animation;
    struct Chr *character;
} CharacterNode;

typedef struct {
    CharacterNode *source;
    s32 restore;
} CharacterMessage;

typedef struct {
    P6Node node;
    u8 pad1C[4];
    float matrix[4][4];
    s32 pair[2];
    CharacterNode *source;
    P6Obj150 *transform;
    P6Node30 *light;
    void *resource;
    MdcHdr *model;
    u32 color;
    u8 baseLevel, lightLevel;
    u8 pad82[2];
    float f84, f88, f8C, f90;
    float progress, step;
    u32 w9C;
    u16 hA0, hA2;
    u16 flags, mode, hA8;
    s16 delay;
    u8 bAC;
    u8 padAD[3];
} CharacterDraw;

enum { RESTORE_CHARACTER = 0x10 };

typedef struct {
    CharacterDraw *draw;
    P6Node *parent;
    CharacterNode *source;
    P6Obj150 *transform;
    P6Node30 *light;
    void *resource;
} CharacterInit;

typedef struct {
    CharacterDraw *draw;
    MdcHdr *buffer;
    s32 size;
    s32 w0C, w10;
    s32 mode;
    void *work;
    s32 flags;
} ModelBuild;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer, pulses;
    CharacterNode *source;
    u8 pad28[8];
    CharacterDraw draw;
    P6Node30 light;
    float f110, f114, f118;
} CharacterEffect;

typedef struct {
    void *task;
    CharacterEffect *work;
} CharacterTask;

typedef struct {
    u8 pad00[8];
    s32 pointsOffset, offset0C;
    u8 pad10[6];
    u16 drawId;
} MeshData;

typedef struct {
    P6Node node;
    P6Obj150 *transform;
    MeshData *mesh;
    u32 color;
} MeshDraw;

typedef struct {
    MeshDraw *draw;
    P6Node *parent;
    P6Obj150 *transform;
    MeshData *mesh;
} MeshInit;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    P6Obj150 transform;
    P6Node30 position;
    P6Node30 scale;
    MeshDraw draw;
} MeshEffect;

typedef struct {
    void *task;
    MeshEffect *work;
} MeshTask;

void func_01B04870(MeshTask *);
void func_01B04998(MeshEffect *, P6Obj150 *, P6Node30 *);
void func_01B05998(MeshInit *);
void func_01B06FE0(CharacterMessage *);
void func_01B03E98(CharacterTask *);
void func_01B05BF8(CharacterDraw **);
void func_01B05C78(ModelBuild *);
void func_01B05E38(CharacterInit *);
s32 func_01B05F48(CharacterDraw **);
s32 func_0010D380(struct Chr *, s32, s32);
s32 func_0010D3A8(struct Chr *, s32, s32);
s32 func_00107BE8(struct Chr *, s32);

#endif
