#include "ffx/dma_channel.h"
/* Two-pass lit textured mesh renderer: back-face (by winding) and guard-band culls each triangle on VU0 and streams
 * 20-triangle GIF packets from two alternating scratchpad banks. Each triangle packet carries a lit pass with the
 * mesh UVs and a second pass whose texture coordinates follow the view-space normals.
 * The including file defines DRAW_TWO_PASS_MESH, TEXTURE_TABLE, GET_PROJECTION_MATRICES, LIGHT_MATRIX and
 * PROJECT_VERTICES. */
#include "vu0.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

#include "textured_mesh_geometry.h"

extern void *Sg_PacketGetPtr(void);
extern void func_002DA610(int, int);
struct Oef2Hdr;
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern struct Oef2Hdr TEXTURE_TABLE;
extern void GET_PROJECTION_MATRICES(Matrix, Matrix);
extern void LIGHT_MATRIX(Matrix);
extern void PROJECT_VERTICES(Vec *, Vec *, int);

#include "textured_mesh_matrix.h"

/* Tier 1.5: four matrix rows into consecutive VU0 registers. */
#define LOAD_ROWS(a, b, c, d, m)                                                                   \
    __asm__ volatile("lqc2 $vf" #a ", 0(%0)\n\tlqc2 $vf" #b ", 16(%0)\n\t"                         \
                     "lqc2 $vf" #c ", 32(%0)\n\tlqc2 $vf" #d ", 48(%0)"                             \
                     :                                                                             \
                     : "r"(m)                                                                      \
                     : "memory")

/* Tier 1.5: three matrix rows into consecutive VU0 registers. */
#define LOAD_ROWS3(a, b, c, m)                                                                     \
    __asm__ volatile("lqc2 $vf" #a ", 0(%0)\n\tlqc2 $vf" #b ", 16(%0)\n\tlqc2 $vf" #c ", 32(%0)"   \
                     :                                                                             \
                     : "r"(m)                                                                      \
                     : "memory")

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
#define CLIP_FLAGS(flags)                                                                          \
    VU0_OP("vnop");                                                                                \
    VU0_OP("ctc2 $0, $vi16");                                                                      \
    VU0_OP("vsub.xyw $vf30, $vf22, $vf21");                                                        \
    __asm__ volatile("vsub.xy $vf30, $vf20, $vf22\n\t"                                             \
                     "vsub.xyw $vf30, $vf23, $vf21\n\tvsub.xy $vf30, $vf20, $vf23\n\t"             \
                     "vsub.xyw $vf30, $vf24, $vf21\n\tvsub.xy $vf30, $vf20, $vf24\n\t"             \
                     "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 $7, $vi16\n\tandi %0, $7, 0xc0" \
                     : "=r"(flags) \
                     : \
                     : "$7")

/* Tier 1.5: STQ of one corner from its 4.12 fixed-point mesh UV. */
/* DEBT(REG): retail unpacks the UV through a3, t0 and t1. */
#define CORNER_UV(vf, uv)                                                                          \
    __asm__ volatile("li $9, 4096\n\tlh $7, 0(%1)\n\tlh $8, 2(%1)\n\t"                             \
                     "pextlw $7, $9, $7\n\tpextlw $9, $0, $8\n\tpextlw $7, $9, $7\n\t"             \
                     "qmtc2 $7, $vf31\n\tvitof12.xyzw $vf31, $vf31\n\t"                            \
                     "vmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0(%0)"                    \
                     :                                                                             \
                     : "r"(p), "r"(uv)                                                             \
                     : "$7", "$8", "$9", "memory")

/* Tier 1.5: STQ of one corner from its view-space normal (second pass). */
#define CORNER_NORMAL_STQ(vf, normal)                                                              \
    __asm__ volatile("lqc2 $vf18, 0(%1)\n\t"                                                       \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n\tvmadday.xyzw ACC, $vf6, $vf18y\n\t"         \
                     "vmaddaz.xyzw ACC, $vf7, $vf18z\n\tvmaddw.xyzw $vf31, $vf8, $vf18w\n\t"       \
                     "vadd.xy $vf31, $vf31, $vf25\n\tvmul.xyzw $vf31, $vf31, $vf12\n\t"            \
                     "vadd.z $vf31, $vf0, $vf25\n\t"                                               \
                     "vmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0(%0)"                    \
                     :                                                                             \
                     : "r"(q), "r"(normal)                                                         \
                     : "memory")

/* Tier 1.5: RGBA of one corner lit by the normal still in vf18 (first pass). */
#define CORNER_LIGHT()                                                                             \
    __asm__ volatile("vmulax.xyzw ACC, $vf9, $vf18x\n\tvmadday.xyzw ACC, $vf10, $vf18y\n\t"        \
                     "vmaddz.xyzw $vf30, $vf11, $vf18z\n\tvmaxx.xyz $vf30, $vf30, $vf0x\n\t"       \
                     "vmulax.xyzw ACC, $vf13, $vf30x\n\tvmadday.xyzw ACC, $vf14, $vf30y\n\t"       \
                     "vmaddaz.xyzw ACC, $vf15, $vf30z\n\tvmaddw.xyzw $vf30, $vf16, $vf0w\n\t"      \
                     "vmul.xyzw $vf30, $vf30, $vf19\n\tvmaxx.xyz $vf30, $vf30, $vf0x\n\t"          \
                     "vminii.xyz $vf30, $vf30, I\n\tvftoi0.xyzw $vf30, $vf30\n\tsqc2 $vf30, 0(%0)" \
                     :                                                                             \
                     : "r"(p)                                                                      \
                     : "memory")

/* Tier 1.5: XYZF2 of one corner into both passes. */
#define CORNER_XYZ(vf)                                                                             \
    __asm__ volatile("vftoi4.xyzw $vf31, $vf" #vf "\n\tsqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 0(%1)"     \
                     :                                                                             \
                     : "r"(p), "r"(q)                                                              \
                     : "memory")

#define WRITE_VERTEX(vf, k)                                                                        \
    CORNER_UV(vf, tri->uv[k]);                                                                     \
    p++;                                                                                           \
    CORNER_NORMAL_STQ(vf, normals[tri->normal[k]]);                                                \
    q += 2;                                                                                        \
    CORNER_LIGHT();                                                                                \
    p->w[3] = litAlpha;                                                                            \
    p++;                                                                                           \
    CORNER_XYZ(vf);                                                                                \
    q++;                                                                                           \
    p++

/* Face normal of the projected triangle (corners stay in vf22..vf24); returns its z. */
static inline float face_z(Vec normal, Triangle *tri, Vec *projected)
{
    /* DEBT(ORDER): projected[tri->vertex[k]] flips addu operands due to sll canonicalization */
    FACE_NORMAL(normal, tri->vertex[0] * 16 + (uptr)projected, tri->vertex[1] * 16 + (uptr)projected,
                tri->vertex[2] * 16 + (uptr)projected);
    return normal[2];
}

static inline void copy_qword(void *dst, void *src)
{
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc keeps scratchpad base 0x700001cc in t0 and loop index s4+1 in t1 (merging swaps t0/t1). */
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void DRAW_TWO_PASS_MESH(int unused, MdcHdr *mesh, Matrix model, Matrix normalMatrix, Matrix light, Matrix texture,
                        int litAlpha, int secondAlpha, int winding)
{
    Matrix screen, camera, transform, lighting;
    Vec neutral, bias, scale;
    u32 color[4];
    Vec normal;
    MdcModelEntry *entry;
    DmaChannel *ch;
    Vec *normals;
    Qword *p;
    Qword *q;
    Qword *pkt;
    u64 tex;
    int full;
    int i, k, info, cnt, left, next;
    int j = 0;
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *projected;

    func_002DA610(0, 0);
    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = (int)(secondAlpha << 7) / (int)color[2];
    tex = *(u64 *)op_oef2_a_get(&TEXTURE_TABLE, 2, 14);

    /* Prefill both scratchpad banks with 20 triangle packets (GIF tag, ALPHA, TEX0 and RGBAQ). */
    for (; j < 2; j = next) {
        next = j + 1;
        p = (j & 1) == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
        p->q = 0;
        p->w[0] = 0x700001CC;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0xB02DC00000008002ULL;
            p->d[1] = 0x04124124126EULL;
            q = p + 12;
            p++;
            p->d[0] = 0x0000008000000044ULL;
            p->d[1] = 0x42;
            q->d[0] = 0x0000008000000048ULL;
            q->d[1] = 0x42;
            q++;
            q->d[0] = tex;
            q++;
            copy_qword(&q[1], color);
            copy_qword(&q[4], color);
            copy_qword(&q[7], color);
            p = q + 9;
        }
    }

    info = 0;
    ch = sceDmaGetChan(2);
    cnt = 0;
    GET_PROJECTION_MATRICES(screen, camera);
    LIGHT_MATRIX(lighting);
    full = 128;
    /* DEBT(TYPE): the narrowing cast gives the divide-by-zero trap its own copy of 128, as in retail. */
    litAlpha = (int)(litAlpha << 7) / (int)(short)full;
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = 0.5f;
    scale[1] = 0.5f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    VU0_SET_I_255();
    __asm__ volatile("vsub.xyzw $vf21, $vf0, $vf0");
    __asm__ volatile("lqc2 $vf25, 0(%0)\n\tlqc2 $vf12, 0(%1)" : : "r"(bias), "r"(scale) : "memory");
    VU0_SET_GUARD_BAND(20);
    LOAD_ROWS(5, 6, 7, 8, texture);
    LOAD_ROWS(13, 14, 15, 16, light);
    neutral[0] = 128.0f;
    neutral[1] = 128.0f;
    neutral[2] = 128.0f;
    neutral[3] = 128.0f;
    __asm__ volatile("lqc2 $vf19, 0(%0)" : : "r"(neutral) : "memory");

    pkt = (Qword *)0x70000000;
    p = (Qword *)0x70000010;
    for (i = 0, entry = mesh->entries; i < mesh->count; entry++, i++) {
        sub = meshPart(entry);
        grp = meshGroups(sub);
        vertices = meshVertices(sub);
        normals = meshNormals(sub);
        multiply_matrix(transform, model, entry->mat);
        multiply_matrix(transform, camera, transform);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        projected = Sg_PacketGetPtr();
        PROJECT_VERTICES(vertices, projected, sub->points);
        multiply_matrix(transform, normalMatrix, entry->mat);
        multiply_matrix(transform, lighting, transform);
        LOAD_ROWS3(9, 10, 11, transform);
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            tex = ((u64)grp->tex0[1] << 32) | grp->tex0[0];
            tri = (Triangle *)(grp + 1);
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    if (winding == 1 ? face_z(normal, tri, projected) > 0.0f
                                     : face_z(normal, tri, projected) < 0.0f) {
                        continue;
                    }
                    {
                        u32 clipped;

                        CLIP_FLAGS(clipped);
                        if (clipped != 0) {
                            continue;
                        }
                    }
                    p += 2;
                    p->d[0] = tex;
                    p++;
                    q = p + 11;
                    WRITE_VERTEX(22, 0);
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
                    p = q;
                    if (++cnt >= 20) {
                        func_002DA610(0, 0);
                        sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                        cnt = 0;
                        info ^= 1;
                        p = info == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
                        pkt = p;
                        p->q = 0;
                        p->w[0] = 0x700001CC;
                        p++;
                    }
                }
            }
            if (cnt != 0) {
                pkt->q = 0;
                pkt->w[0] = (cnt * 23) | 0x70000000;
                cnt = 0;
                func_002DA610(0, 0);
                sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                info ^= 1;
                p = info == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
                pkt = p;
                p->q = 0;
                p->w[0] = 0x700001CC;
                p++;
            }
        }
    }
    func_002DA610(0, 0);
}
