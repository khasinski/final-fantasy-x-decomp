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
    EgoNode node;
    u8 pad1C[0x38];
    s32 animation;
    struct Chr *character;
} CharacterNode;

typedef struct {
    CharacterNode *source;
    s32 restore;
} CharacterMessage;

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    float matrix[4][4];
    s32 pair[2];
    CharacterNode *source;
    EgoStdMat *transform;
    EgoVec *light;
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
    EgoNode *parent;
    CharacterNode *source;
    EgoStdMat *transform;
    EgoVec *light;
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
    EgoVec light;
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
    EgoNode node;
    EgoStdMat *transform;
    MeshData *mesh;
    u32 color;
} MeshDraw;

typedef struct {
    MeshDraw *draw;
    EgoNode *parent;
    EgoStdMat *transform;
    MeshData *mesh;
} MeshInit;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    EgoStdMat transform;
    EgoVec position;
    EgoVec scale;
    MeshDraw draw;
} MeshEffect;

typedef struct {
    void *task;
    MeshEffect *work;
} MeshTask;

void passado_needle_mesh_task(MeshTask *);
void passado_needle_mesh_start(MeshEffect *, EgoStdMat *, EgoVec *);
void EgoOmd_init(MeshInit *);
void func_01B06FE0(CharacterMessage *);
void passado_chr_glow_task(CharacterTask *);
void EgoChrOvr_restore_chr(CharacterDraw **);
void EgoChrOvr_build_mdc(ModelBuild *);
void EgoChrOvr_init(CharacterInit *);
s32 EgoChrOvr_cleanup_norm(CharacterDraw **);
s32 Ch_TextureSetImageBase(struct Chr *, s32, s32);
s32 Ch_TextureSetClutBase(struct Chr *, s32, s32);
s32 Ch_SetCalcNorm(struct Chr *, s32);

#endif
