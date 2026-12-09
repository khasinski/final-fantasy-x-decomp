#ifndef FFX_WIP_MESH_WORK_H
#define FFX_WIP_MESH_WORK_H

#include "common.h"
#include "vu0.h"
typedef unsigned long U64;
typedef float Vec[4] __attribute__((aligned(16)));
typedef union {
    u_long128 q;
    U64 d[2];
    u32 w[4];
    int i[4];
    u16 h[8];
    u8 b[16];
    float f[4];
} Q;
typedef struct {
    u32 flags, groups, vertices, normals;
    s16 faces, nvertices, nnormals;
    u8 blend0, blend1;
} Mesh;
typedef struct {
    u8 flags;
    s8 type;
    s16 count;
    u32 color, tex0lo, tex0hi;
    u8 pad[16];
} Group;
typedef struct {
    u16 vertex[3], spare;
    u32 uv[3];
    u16 normal[3], unused;
} Face;
typedef struct {
    Vec xyz;
    u32 extras[3], fog;
} Projected;
typedef union {
    Q block[5];
    struct {
        u32 flags;
        Projected *projected;
        union { u16 combined; u8 bytes[2]; } blend;
        u16 reserved0A, textureBase, textureBufferWidth;
        s32 textureOffset[2];
        u32 colorScale, tint;
        Vec *projection, *normalMatrix, *lightMatrix, *worldMatrix;
        u32 reserved30[2];
        Vec *positions, *normals;
        u32 reserved40;
        Vec *depthMatrix;
        u32 reserved48;
        u8 ambientMix, reserved4D[3];
    } fields;
} MeshDrawRequest;
typedef char AssertMeshRequest[sizeof(MeshDrawRequest) == 0x50 ? 1 : -1];
typedef struct {
    Q st, color, xyzf;
} PacketVertex;
typedef struct {
    Q dma, giftag;
    PacketVertex vertices[8 * 3];
    u8 unused[0x800 - 2 * sizeof(Q) - 24 * sizeof(PacketVertex)];
} FaceBank;
typedef union {
    u8 bytes[0x1800];
    struct {
        u8 beforeMap[0x420];
        s16 *faceMap;
        union { int index; u16 half[2]; } cursor;
        u8 pad428[8];
        struct P3FadeEnt *entries, *current;
    } mapped;
    struct {
        u8 beforeMaterial[0x100];
        Q material[6];
        u8 beforeFaceTags[0x80];
        union { Q untexturedTag; u32 acceptedFaces; } batchState;
        Q faceTag;
        u8 beforeBatch[0xc0];
        u16 batchBytes, batchQwords;
        u8 beforeColor[0x1c];
        Vec groupColor;
        u8 beforeContext[0x10];
        MeshDrawRequest request;
        Vec colorScale;
        Q textureOffset;
        Vec tint;
        u8 beforeTransformed[0x10];
        Vec *lighting;
        Projected *projected;
        u8 beforeWeights[0x68];
        union { Vec *weights; Vec *generatedUV; } attributes;
        u8 beforeRange[0xc];
        union {
            struct { float lowerY, centerY, upperY, unused41C, lowerRadius, unused424, upperRadius; } fade;
            struct { float unused410, limitY, limitZ, unused41c, unused420, rateY, rateZ; } selection;
        } range;
        u32 unused42c;
        u16 selectedVertex;
        u8 beforeBanks[0x800 - 0x432];
        FaceBank banks[2];
    } layout;
} Scratch;

/* The caller's P3Req also supplies the rectangle at 0x50..0x57.
 * The resident helper copies the first five quadwords into scratch at 0x300. */
struct P3Req;
extern MeshDrawRequest *func_002B73D8(Mesh *, struct P3Req *, Scratch *);
typedef char AssertBanks[(offsetof(Scratch, layout.banks) == 0x800) ? 1 : -1];
typedef char AssertScratch[(sizeof(Scratch) == 0x1800) ? 1 : -1];
extern Q D_004F43A0[];
extern int D_006F2E60[];
extern void *func_002B3888(int);
extern void func_002B39C0(int);
extern u32 func_002B7320(void);
static inline u_long128 rgba(u32 x) {
    u_long128 a;
    MMI_OP2Z("pextlb", a, x);
    MMI_OP2Z("pextlh", a, a);
    return a;
}

static inline void wait_gif(void)
{
    volatile u32 *channel = (volatile u32 *)0x1000a000;
    while (channel[0] & 0x100) {
    }
}

static inline void start_gif(Q *packet)
{
    volatile u32 *channel = (volatile u32 *)0x1000a000;
    if (channel[12] != 0xffffffff)
        channel[12] = (u32)packet | 0x80000000;
    channel[8] = 0;
    channel[0] = 0x105;
}

static inline int mesh_texture_offset(int offset, int dimension)
{
    int period = (s32)((u32)dimension << 16);
    return ((offset % period) >> 4) / dimension;
}

extern int D_003F3900[];

static inline void mesh_set_texture_offset(Scratch *work, MeshDrawRequest *args, U64 tex)
{
    int width = D_003F3900[(tex >> 26) & 15];
    int height = D_003F3900[(tex >> 30) & 15];

    work->layout.textureOffset.q = 0;
    work->layout.textureOffset.i[0] = mesh_texture_offset(args->fields.textureOffset[0], width);
    work->layout.textureOffset.i[1] = mesh_texture_offset(args->fields.textureOffset[1], height);
}

static inline u_long128 mesh_generated_st(Q *uv, Q *offset) {
    u_long128 q, high = 4096;
    MMI_OP3("pcpyld", q, high, uv->q);
    MMI_OP3("paddw", q, q, offset->q);
    return q;
}

static inline u_long128 mesh_packed_position(u_long128 value, u_long128 xyzMask, u_long128 zBias) {
    MMI_OP3("pand", value, value, xyzMask);
    MMI_OP3("paddw", value, value, zBias);
    return value;
}

/* Each face stores S in the low half and T in the high half. */
static inline u_long128 mesh_packed_signed_st(u32 st, Q *offset) {
    u_long128 expanded;
    u_long128 unitQ = 4096;
    MMI_OP2Z("pextlh", expanded, st);
    MMI_OPI("psllw", expanded, expanded, 16);
    MMI_OPI("psraw", expanded, expanded, 16);
    MMI_OP3("pcpyld", expanded, unitQ, expanded);
    MMI_OP3("paddw", expanded, expanded, offset->q);
    return expanded;
}

#define MESH_TRANSFORM_POINT(a, b, c, d, result) \
    VU0_OP("vmulax.xyzw ACC,$vf" #a ",$vf28x"); \
    VU0_OP("vmadday.xyzw ACC,$vf" #b ",$vf28y"); \
    VU0_OP("vmaddaz.xyzw ACC,$vf" #c ",$vf28z"); \
    VU0_OP("vmaddw.xyzw $vf" #result ",$vf" #d ",$vf28w")

#endif
