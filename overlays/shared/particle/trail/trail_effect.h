#ifndef FFX_TRAIL_EFFECT_H
#define FFX_TRAIL_EFFECT_H

#include "ffx/shape_animation.h"
#include "trail_ring.h"
#include "trail_trace.h"
#include "ffx/op_timed.h"

typedef struct {
    EgoNode node;
    u8 pad1C[0x84];
    float world[4][4];
} TrailTransform;

typedef struct {
    u8 pad00[0x58];
    void *p58;
} TrailCharacter;

/* The emitter reads the direction immediately after the ten recorded samples. */
typedef struct {
    TrailRing ring;
    u8 pad2C[4];
    float samples[10][4];
    float direction[4];
    TrailTransform *root;
    TrailTransform *tip;
    float elapsedSquared;
    float elapsed;
    u16 sampleCount;
    u16 recording;
    TrailCharacter *character;
    u32 mode;
    s32 hit;
    MdcHdr *collision;
} TrailAttachment;

typedef struct {
    u32 flags, unused04, offset08, offset0C;
    u8 pad10[6];
    u16 material;
} TrailModel;
typedef struct TrailEffect {
    EgoNode node;
    u32 unused1C;
    EgoFloat4 positions[64], velocities[64];
    SpriteFrameCursor animation[64];
    void *root;                 /* TrailTransform, accessed via trailWorldMatrix */
    TrailAttachment *trail;
    TrailTransform *tip;
    void *sprite;               /* ShapeAnimation, kept opaque for initialization order */
    TrailModel *model;
    float stripOpacity;
    float gapOpacity;
    s8 cooldown;
    u8 cursor;
    u16 pad93E;
    s32 gradedCallbackId;
    s32 stripCallbackId;
    u32 projected;
    u32 center, edge;
} TrailEffect;

static inline void *trailWorldMatrix(TrailEffect *effect)
{
    TrailTransform *root = effect->root;
    return root->world;
}

/* Binary prefix of OmdH, through vna. An OMD's pa, va and na fields
 * are byte offsets from the beginning of its backing storage. */
typedef struct {
    s32 flag, pa, va, na;
    s16 pc, vc, nc;
    union {
        struct {
            u8 alpha, alphafix;
        } b;
        u16 material;
    } blend;
    s16 reserved[2];
    s32 vna;
} TrailHeader;
/* OmdPrimH and OmdG4 layouts used by the resident model renderer. */
typedef struct {
    s8 flag, ptype;
    s16 pc;
    u8 tno, timposx, res[2];
    unsigned long tex0;
} TrailPrim;
typedef struct {
    u32 colors[4];
    u16 indices[4];
} TrailQuad;
typedef struct {
    u32 flags;
    void *context;
    u8 material;
    u8 reserved9[3];
    u32 zeroC;
    unsigned long offset;
    u32 color, zero1C;
    void *projection[4], *light;
    void *packet;
    void *vertices;
    void *normals;
    u32 zero40;
    void *override;
    u8 reserved48[0x28];
} TrailDraw;

#endif
