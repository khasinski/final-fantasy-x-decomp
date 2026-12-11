/* Three-pass shard renderer: back-face and guard-band culls each OMD type-3 triangle on VU0 and streams ten-triangle
 * GIF packets from two alternating scratchpad banks. Each triangle packet carries a pass with the mesh UVs, a pass
 * with the overlay mesh UVs shifted by (u, v), and a pass whose texture coordinates follow the view-space normals.
 * The including file defines DRAW_SHARD, GET_PROJECTION_MATRICES, GET_FOG_VECTORS and PROJECT_VERTICES. */
#include "vu0.h"
#include "ffx/t2.h"

typedef float ShardVec[4] __attribute__((aligned(16)));
typedef ShardVec ShardMatrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} ShardQword;

/* OMD type 3 uses a 40-byte per-triangle record after the 16-byte primitive header. */
typedef struct {
    u8 colors[12];
    u16 vertex[3];
    u16 pad12;
    s16 uv[3][2];
    u16 normal[3];
    u16 pad26;
} ShardTriangle;

extern void *func_001038F8(void);
extern void GET_PROJECTION_MATRICES(ShardMatrix, ShardMatrix);
extern void GET_FOG_VECTORS(ShardVec, s32 *);
extern void PROJECT_VERTICES(void *, void *, void *, int);

#include "textured_mesh_matrix.h"

/* Tier 1.5: load the three projected corners into vf22..vf24 and store their face normal. */
#define FACE_NORMAL(dst, a, b, c)                                                                  \
    __asm__ volatile("lqc2 $vf22, 0(%1)\n\tlqc2 $vf23, 0(%2)\n\tlqc2 $vf24, 0(%3)\n\t"             \
                     "vsub.xyz $vf31, $vf23, $vf22\n\tvsub.xyz $vf30, $vf24, $vf22\n\t"            \
                     "vopmula.xyz ACC, $vf31, $vf30\n\tvopmsub.xyz $vf30, $vf30, $vf31\n\t"        \
                     "sqc2 $vf30, 0(%0)"                                                           \
                     :                                                                             \
                     : "r"(dst), "r"(a), "r"(b), "r"(c)                                            \
                     : "memory")

/* Tier 1.5: sign flags of the three corners against the 0..4096 guard band. */
/* DEBT(REG): retail reads the clip flags through a3 and masks them inside the block. */
#define CLIP_FLAGS(flags)                                                                          \
    VU0_OP("vnop");                                                                                \
    VU0_OP("ctc2 $0, $vi16");                                                                      \
    VU0_OP("vsub.xyw $vf30, $vf22, $vf21");                                                        \
    __asm__ volatile("vsub.xy $vf30, $vf20, $vf22\n\t"                                             \
                     "vsub.xyw $vf30, $vf23, $vf21\n\tvsub.xy $vf30, $vf20, $vf23\n\t"             \
                     "vsub.xyw $vf30, $vf24, $vf21\n\tvsub.xy $vf30, $vf20, $vf24\n\t"             \
                     "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 $7, $vi16\n\tandi %0, $7, 0xc0" \
                     : "=r"(flags)                                                                 \
                     :                                                                             \
                     : "$7")

/* Tier 1.5: STQ of one corner from its 4.12 fixed-point mesh UV (first pass). */
/* DEBT(REG): retail unpacks the UV through a3, t0 and t1. */
#define CORNER_UV(vf, uv)                                                                          \
    __asm__ volatile("li $9, 4096\n\tlh $7, 0(%1)\n\tlh $8, 2(%1)\n\t"                             \
                     "pextlw $7, $9, $7\n\tpextlw $9, $0, $8\n\tpextlw $7, $9, $7\n\t"             \
                     "qmtc2 $7, $vf31\n\tvitof12.xyzw $vf31, $vf31\n\t"                            \
                     "vmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0(%0)"                    \
                     :                                                                             \
                     : "r"(p), "r"(uv)                                                             \
                     : "$7", "$8", "$9", "memory")

/* Tier 1.5: STQ of one corner from the overlay UV shifted by vf19 (second pass, eleven quadwords on). */
/* DEBT(REG): retail unpacks the UV through a3, t0 and t1. */
#define CORNER_SHIFTED_UV(vf, uv)                                                                  \
    __asm__ volatile("li $9, 4096\n\tlh $7, 0(%1)\n\tlh $8, 2(%1)\n\t"                             \
                     "pextlw $7, $9, $7\n\tpextlw $9, $0, $8\n\tpextlw $7, $9, $7\n\t"             \
                     "qmtc2 $7, $vf31\n\tvitof12.xyzw $vf31, $vf31\n\t"                            \
                     "vadd.xy $vf31, $vf31, $vf19\n\t"                                             \
                     "vmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0xb0(%0)"                 \
                     :                                                                             \
                     : "r"(p), "r"(uv)                                                             \
                     : "$7", "$8", "$9", "memory")

/* Tier 1.5: STQ of one corner from its view-space normal (third pass, 22 quadwords on). */
/* DEBT(REG): retail unpacks the normal through a3, t0, t1 and t2. */
#define CORNER_NORMAL_STQ(vf, normal)                                                              \
    __asm__ volatile("li $10, 4096\n\tlh $7, 0(%1)\n\tlh $8, 2(%1)\n\tlh $9, 4(%1)\n\t"            \
                     "pextlw $7, $9, $7\n\tpextlw $9, $10, $8\n\tpextlw $7, $9, $7\n\t"            \
                     "qmtc2 $7, $vf18\n\tvitof12.xyzw $vf18, $vf18\n\t"                            \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n\tvmadday.xyzw ACC, $vf6, $vf18y\n\t"         \
                     "vmaddaz.xyzw ACC, $vf7, $vf18z\n\tvmaddw.xyzw $vf31, $vf8, $vf18w\n\t"       \
                     "vadd.xy $vf31, $vf31, $vf25\n\tvmul.xyzw $vf31, $vf31, $vf12\n\t"            \
                     "vadd.z $vf31, $vf0, $vf25\n\t"                                               \
                     "vmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0x160(%0)"                \
                     :                                                                             \
                     : "r"(p), "r"(normal)                                                         \
                     : "$7", "$8", "$9", "$10", "memory")

/* Tier 1.5: XYZF2 of one corner into all three passes. The auxiliary depth word is read but unused. */
#define CORNER_XYZ(vf, depth)                                                                      \
    __asm__ volatile("vftoi4.xyzw $vf31, $vf" #vf "\n\t"                                           \
                     "sqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 0xb0(%0)\n\tsqc2 $vf31, 0x160(%0)"          \
                     :                                                                             \
                     : "r"(p), "r"(depth)                                                          \
                     : "memory")

#define WRITE_VERTEX(vf, k)                                                                        \
    CORNER_UV(vf, tri->uv[k]);                                                                     \
    CORNER_SHIFTED_UV(vf, overlay->uv[k]);                                                         \
    CORNER_NORMAL_STQ(vf, normals[tri->normal[k]]);                                                \
    p += 2;                                                                                        \
    CORNER_XYZ(vf, depth[tri->vertex[k]])

/* DEBT(REG): retail copies every colour quadword through a3. */
static inline void copy_qword(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

void DRAW_SHARD(OmdH *mesh, OmdH *overlayMesh, ShardMatrix model, ShardMatrix normalMatrix, u64 secondTexture,
                u64 thirdTexture, int firstAlpha, int secondAlpha, int thirdAlpha, int tint, float u, float v)
{
    ShardMatrix screen, camera, transform;
    ShardVec bias, scale, shift, fogParameters;
    s32 fogColor[4];
    ShardQword colors[3];
    ShardVec normal;
    void *ch;
    ShardQword *p, *q, *r, *pkt;
    OmdPrimH *group, *otherGroup;
    ShardTriangle *tri, *overlay;
    s16(*normals)[3];
    ShardVec *projected;
    float *depth;
    void *vertices;
    u64 tex;
    int k, left, next, used, info;
    int i = 0;

    func_002DA610(0, 0);
    colors[0].w[0] = 128;
    colors[0].w[1] = 128;
    colors[0].w[2] = 128;
    colors[0].w[3] = (int)(firstAlpha << 7) / (int)colors[0].w[2];
    colors[1].w[0] = tint + 64;
    colors[1].w[1] = 64;
    colors[1].w[2] = 128;
    colors[1].w[3] = (int)(secondAlpha << 7) / (int)colors[1].w[2];
    colors[2].w[0] = 128;
    colors[2].w[1] = 128;
    colors[2].w[2] = 128;
    colors[2].w[3] = (int)(thirdAlpha << 7) / (int)colors[2].w[2];

    /* Prefill both scratchpad banks with ten triangle packets (GIF tag, ALPHA, TEX0 and RGBAQ of all passes). */
    for (; i < 2; i = next) {
        next = i + 1;
        p = (ShardQword *)((i & 1) == 0 ? 0x70000000 : 0x70002000);
        p->q = 0;
        p->w[0] = 0x70000154;
        p++;
        for (k = 9; k >= 0; k--) {
            q = p + 12;
            r = p + 23;
            p->q = 0;
            p->d[0] = 0xB02DC00000008003ULL;
            p->d[1] = 0x04124124126EULL;
            p++;
            p->d[0] = 0x0000008000000044ULL;
            p->d[1] = 0x42;
            p++;
            copy_qword(&p[2], &colors[0]);
            copy_qword(&p[5], &colors[0]);
            copy_qword(&p[8], &colors[0]);
            q->d[0] = 0x0000008000000048ULL;
            q->d[1] = 0x42;
            q++;
            q->d[0] = secondTexture;
            q++;
            copy_qword(&q[1], &colors[1]);
            copy_qword(&q[4], &colors[1]);
            copy_qword(&q[7], &colors[1]);
            r->d[0] = 0x0000008000000048ULL;
            r->d[1] = 0x42;
            r++;
            r->d[0] = thirdTexture;
            r++;
            copy_qword(&r[1], &colors[2]);
            copy_qword(&r[4], &colors[2]);
            copy_qword(&r[7], &colors[2]);
            p = r + 9;
        }
    }

    info = 0;
    ch = func_002DB6D8(2);
    used = 0;
    GET_PROJECTION_MATRICES(screen, camera);
    GET_FOG_VECTORS(fogParameters, fogColor);
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = 0.5f;
    scale[1] = 0.5f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    shift[0] = u;
    shift[1] = v;
    shift[2] = 0.0f;
    shift[3] = 0.0f;
    {
        /* DEBT(REG): retail builds I = 255.0f in a3 right before the ctc2. */
        register u32 unit __asm__("$7");

        /* DEBT(ORDER): keeps the lui after the vector stores. */
        __asm__ volatile("lui %0, 0x437f" : "=r"(unit));
        VU0_CTC2(21, unit);
    }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    __asm__ volatile("lqc2 $vf25, 0(%0)\n\tlqc2 $vf12, 0(%1)\n\tlqc2 $vf19, 0(%2)"
                     :
                     : "r"(bias), "r"(scale), "r"(shift)
                     : "memory");
    VU0_LQC2(17, 0, fogParameters);
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register u64 guard __asm__("$7") = 0x4580000045800000ULL;
        VU0_QMTC2(20, guard);
    }
    __asm__ volatile("lqc2 $vf5, 0(%0)\n\tlqc2 $vf6, 16(%0)\n\tlqc2 $vf7, 32(%0)\n\tlqc2 $vf8, 48(%0)"
                     :
                     : "r"(normalMatrix)
                     : "memory");

    pkt = (ShardQword *)0x70000000;
    p = (ShardQword *)0x70000010;
    group = (OmdPrimH *)((u8 *)mesh + mesh->pa);
    vertices = (u8 *)mesh + mesh->va;
    otherGroup = (OmdPrimH *)((u8 *)overlayMesh + overlayMesh->pa);
    normals = (s16(*)[3])((u8 *)mesh + mesh->na);
    multiply_matrix(transform, camera, model);
    multiply_matrix(transform, screen, transform);
    VU0_LOAD_MATRIX_ROWS(transform);
    projected = func_001038F8();
    depth = (float *)((u8 *)func_001038F8() + 0x80000);
    PROJECT_VERTICES(vertices, projected, depth, mesh->vc);
    for (left = mesh->pc; left > 0; left -= group->pc, group = (OmdPrimH *)tri) {
        tex = ((u64)group->tex0[1] << 32) | group->tex0[0];
        tri = (ShardTriangle *)(group + 1);
        overlay = (ShardTriangle *)(otherGroup + 1);
        if (group->ptype == 3) {
            for (i = 0; i < group->pc; i++, tri++, overlay++) {
                u32 clipped;

                FACE_NORMAL(normal, tri->vertex[0] * 16 + (u32)projected, tri->vertex[1] * 16 + (u32)projected,
                            tri->vertex[2] * 16 + (u32)projected);
                if (normal[2] < 0.0f) {
                    continue;
                }
                CLIP_FLAGS(clipped);
                if (clipped != 0) {
                    continue;
                }
                p += 2;
                p->d[0] = tex;
                p++;
                WRITE_VERTEX(22, 0);
                p++;
                WRITE_VERTEX(23, 1);
                p++;
                WRITE_VERTEX(24, 2);
                p += 23;
                if (++used >= 10) {
                    func_002DA610(0, 0);
                    func_002DBA28(ch, (u32)pkt | 0x80000000);
                    used = 0;
                    info ^= 1;
                    p = (ShardQword *)(info == 0 ? 0x70000000 : 0x70002000);
                    pkt = p;
                    p->q = 0;
                    p->w[0] = 0x70000154;
                    p++;
                }
            }
        }
        if (used != 0) {
            pkt->q = 0;
            pkt->w[0] = (used * 34) | 0x70000000;
            used = 0;
            func_002DA610(0, 0);
            func_002DBA28(ch, (u32)pkt | 0x80000000);
            info ^= 1;
            p = (ShardQword *)(info == 0 ? 0x70000000 : 0x70002000);
            pkt = p;
            p->q = 0;
            p->w[0] = 0x70000154;
            p++;
        }
        otherGroup = (OmdPrimH *)overlay;
    }
    func_002DA610(0, 0);
}
