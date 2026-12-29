#ifndef FFX_P4_OVERLAY_H
#define FFX_P4_OVERLAY_H

#include "ffx/oef2.h"

/* Package p4: oef polygon-shard effect library shared by ~130 group 0x11 containers
 * (TU families F6, F10, F12 in docs/overlay-families.tsv). */

#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"

/* One source triangle of a shard model (32 bytes). */
typedef struct P4SrcTri {
    u32 col[3];        /* 0x00 per-vertex RGBA */
    s16 vtx[3];        /* 0x0C indices into the s16[3] vertex table */
    s16 pad12;
    u32 uv[3];         /* 0x14 */
} P4SrcTri;

/* Shard model header, an OmdH with one group of triangles; vertex table at (u8 *)hdr + vtx_ofs. */
typedef struct P4SrcModel {
    u32 flags;         /* 0x00: bit 2 enables texture repeat on both axes */
    s32 prim_ofs;
    s32 vtx_ofs;       /* 0x08 */
    s32 nrm_ofs;
    s16 count;         /* 0x10 */
    s16 vtx_count;
    s16 nrm_count;
    u16 alpha;         /* 0x16: ALPHA_1 selectors in the low byte, FIX in the high byte */
    u8 pad18[0x10];
    unsigned long long tex0; /* 0x28 */
    P4SrcTri tri[0];   /* 0x30 */
} P4SrcModel;

/* One live shard (256 bytes). */
typedef struct P4Shard {
    u32 col[3];        /* 0x00 */
    u32 pad0C;
    float rel[3][4];   /* 0x10 vertices relative to pos */
    u32 uv[3];         /* 0x40 */
    u32 pad4C;
    float pos[4];      /* 0x50 */
    float vel[4];      /* 0x60 */
    float acc[4];      /* 0x70 */
    float rot[4];      /* 0x80 */
    float rvel[4];     /* 0x90 */
    float racc[4];     /* 0xA0 */
    s32 life;          /* 0xB0 */
    s32 wait;          /* 0xB4 */
    u8 padB8[8];
    float mtx[4][4];   /* 0xC0: rotation basis followed by translation at 0xF0 */
} P4Shard;

enum P4ShardPositionMode {
    P4_SHARD_CARTESIAN = 0,
    P4_SHARD_CYLINDRICAL = 1
};

typedef struct P4Shards {
    u32 flags;         /* 0x00: bit 2 enables texture repeat on both axes */
    s32 count;         /* 0x04 */
    unsigned long long tex0; /* 0x08 */
    u16 alpha;         /* 0x10: packed as in P4SrcModel */
    u16 mode;          /* 0x12 */
    u8 pad14[0x0C];
    P4Shard shard[0];  /* 0x20 */
} P4Shards;

/* Spawn parameters (s16 words). */
typedef struct P4Param {
    u16 positionMode;
    u16 completionFlags;   /* ORed into the script flags when no shard emits a packet. */
    s16 scale;         /* 0x04, 1/4096 units */
    s16 vel[3];        /* 0x06 */
    s16 vel_rnd[3];    /* 0x0C */
    s16 acc[3];        /* 0x12 */
    s16 acc_rnd[3];    /* 0x18 */
    s16 rvel[3];       /* 0x1E */
    s16 rvel_rnd[3];   /* 0x24 */
    s16 racc[3];       /* 0x2A */
    s16 racc_rnd[3];   /* 0x30 */
    s16 life;          /* 0x36 */
    s16 wait;          /* 0x38 */
    s16 wait_rnd;      /* 0x3A */
} P4Param;

typedef unsigned long u_long64; /* 64-bit on ee-gcc */

/* GS SPRITE primitive in a PACKED GIF packet (80 bytes): ST, RGBAQ, XYZ2, ST, XYZ2. */
typedef struct P4Sprite {
    float st0[4];      /* 0x00 */
    s32 rgba[4];       /* 0x10 */
    s32 xyz0[4];       /* 0x20 */
    float st1[4];      /* 0x30 */
    s32 xyz1[4];       /* 0x40 */
} P4Sprite;

extern u_long128 g_GsEnvInitPacket[];  /* default GS environment (A+D register pairs) */

float op_random(float range);
int op_irandom(int range);
float op_deg_get(float *v, float x0, float z0, float x1, float z1);
void *op_spr_alloc(int size);
void op_spr_free(int size);
void FlushCache(int a);
int sceGsSyncPath(int a, int b);
void *op_malloc(void *heap, int size);
ScriptSub *opus_no_get(OpusPool *pool, ScriptSub *sub, s16 id);
void op_unit_m(float *m);
void op_unit_m_scale2(void *m, float *scale);
void op_rt_m_zxy(void *dst, void *m, s32 *angles, Vec4 *position);
void op_apply_m_w1(float *dst, void *m, float *v);
void op_xyz_scale(float *dst, float *src, float s);

#endif /* FFX_P4_OVERLAY_H */
