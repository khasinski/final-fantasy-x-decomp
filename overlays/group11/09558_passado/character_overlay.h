#ifndef FFX_09558_MODEL_NODE_H
#define FFX_09558_MODEL_NODE_H

#include "ffx/model_draw_types.h"
#include "ffx/mdc_model.h"
#include "ffx/oef2.h"
#include "shared/ego/effect_scheduler.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/task/scene_translation.h"
#include "shared/ego/node/attach.h"
#include "shared/ego/node/node_visit.h"

typedef struct {
    EgoNode node;
    u8 pad1C[4];
    float matrix[4][4];
    u32 tex0[2];                /* GS register TEX0 of the texture */
    EgoNode *source;            /* EgoChr */
    EgoStdMat *transform;
    EgoVec *light;
    Oef2Texture *texture;
    MdcHdr *model;
    u32 color;
    u8 baseLevel, lightLevel;
    u8 pad82[2];
    float fogEdgeY, fogBlendHeight, fogEdgeYGoal, fogEdgeYStep;
    float progress, step;
    u32 clutData;
    u16 clutAddress, clutSize16;
    u16 flags, mode, rampWidth;
    s16 delay;
    u8 clutFormat;
    u8 padAD[3];
} CharacterDraw;

enum { RESTORE_CHARACTER = 0x10 };

typedef struct {
    CharacterDraw *draw;
    EgoNode *parent;
    EgoChr *source;
    EgoStdMat *transform;
    EgoVec *light;
    Oef2Texture *texture;
} CharacterInit;

typedef struct {
    CharacterDraw *draw;
    MdcHdr *buffer;
    s32 size;
    s32 imageAddress, clutAddress; /* in words, 64 times the base; not read here */
    s32 mode;
    void *work;
    s32 hide;                   /* leave out the hidden parts */
} ModelBuild;

/* Second model over the character that glows. */
typedef struct {
    EgoTask task;
    u32 state;
    s32 timer, pulses;
    EgoChr *source;
    u8 pad28[8];
    CharacterDraw draw;
    SceneTranslation light;
} CharacterEffect;

/* Mesh of the effect file, see OmdH. */
typedef struct {
    u8 pad00[8];
    s32 positions, normals;     /* offsets from the start of the mesh */
    u8 pad10[6];
    u16 alphaBlend;
} MeshData;

/* EgoOmd as the runtime sees it, with the color as one word. */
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

/* Needle that flies away from the character. */
typedef struct {
    EgoTask task;
    u32 state;
    s32 timer;
    EgoStdMat transform;
    EgoVec position;
    EgoVec scale;
    EgoOmd draw;
} MeshEffect;

void passado_needle_mesh_task(EgoTaskCall *);
void passado_needle_mesh_start(MeshEffect *, EgoStdMat *, EgoVec *);
void EgoChr_set_draw_en_effect(void *);
void passado_chr_glow_task(EgoTaskCall *);
void EgoChrOvr_restore_chr(CharacterDraw **);
void EgoChrOvr_build_mdc(ModelBuild *);
void EgoChrOvr_init(CharacterInit *);
s32 EgoChrOvr_cleanup_norm(CharacterDraw **);
s32 Ch_TextureSetImageBase(struct Chr *, s32, s32);
s32 Ch_TextureSetClutBase(struct Chr *, s32, s32);
s32 Ch_SetCalcNorm(struct Chr *, s32);

/* 0 sets the flag of Ch_DrawEnEffect for the character, 1 clears it. */
static __inline__ void ego_chr_set_draw_en_effect(EgoChr *chr, s32 off)
{
    struct {
        EgoChr *chr;
        s32 off;
    } m;
    m.chr = chr;
    m.off = off;
    EgoChr_set_draw_en_effect(&m);
}

/* Draws the character a second time with `texture`; `light` is the position of the light. */
static __inline__ void ego_chr_ovr_init(CharacterDraw *draw, EgoNode *parent, EgoChr *source, EgoStdMat *transform,
                                        EgoVec *light, Oef2Texture *texture)
{
    CharacterInit m;
    m.draw = draw;
    m.parent = parent;
    m.source = source;
    m.transform = transform;
    m.light = light;
    m.texture = texture;
    EgoChrOvr_init(&m);
}

/* Builds the packets of the model in `buffer`; `work` is scratch memory. */
static __inline__ void ego_chr_ovr_build_mdc(CharacterDraw *draw, MdcHdr *buffer, s32 size, s32 imageAddress,
                                             s32 clutAddress, s32 mode, void *work, s32 hide)
{
    ModelBuild m;
    m.draw = draw;
    m.buffer = buffer;
    m.size = size;
    m.imageAddress = imageAddress;
    m.clutAddress = clutAddress;
    m.mode = mode;
    m.work = work;
    m.hide = hide;
    EgoChrOvr_build_mdc(&m);
}

static __inline__ void ego_chr_ovr_cleanup_norm(CharacterDraw *draw)
{
    CharacterDraw *m = draw;
    EgoChrOvr_cleanup_norm(&m);
}

static __inline__ void ego_chr_ovr_restore_chr(CharacterDraw *draw)
{
    CharacterDraw *m = draw;
    EgoChrOvr_restore_chr(&m);
}

#endif
