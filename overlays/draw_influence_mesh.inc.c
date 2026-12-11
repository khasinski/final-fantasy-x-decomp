/* Lit, fogged textured mesh renderer whose vertex alpha follows a set of influence spheres: back-face and
 * guard-band culls each triangle on VU0 and streams GIF packets from two alternating scratchpad banks.
 * The including file defines DRAW_INFLUENCE_MESH, DEPTH_PARAMS, PROJECT_MATRICES, LIGHT_MATRIX, PROJECT_POINTS and
 * COMPUTE_ALPHA, and PACKED_SIGNED_UV when the mesh UVs are signed 4.12 fixed point. */
#include "vu0.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

#include "p1_overlay.h"
#include "textured_mesh_geometry.h"

typedef struct {
    Vec position, transformed;
    float radius;
    u8 extra[28];
} Influence;

extern void *func_001038F8(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, u32);
extern void func_002DA610(int, int);
extern void DEPTH_PARAMS(Vec, int *);
extern void PROJECT_MATRICES(Matrix, Matrix);
extern void LIGHT_MATRIX(Matrix);
extern void PROJECT_POINTS(Matrix, Vec *, Vec *, int, Vec *, Matrix, float *);
extern void COMPUTE_ALPHA(float *, Vec *, int, Influence *, int);

#include "textured_mesh_matrix.h"

#ifdef PACKED_SIGNED_UV
#define TRIANGLES_PER_BANK 20
#else
#define TRIANGLES_PER_BANK 40
#endif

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

#ifdef PACKED_SIGNED_UV
/* DEBT(REG): a repeated operand raises the face normal and color addresses to retail's s4/s3. */
#define NORMAL_PIN(x) , "r"(x)
#define COLOR_PIN(x) , "r"(x)
#else
#define NORMAL_PIN(x)
#define COLOR_PIN(x)
#endif

/* Tier 1.5: one influence centre into object space. */
#define TRANSFORM_INFLUENCE(dst, src, m)                                                           \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tlqc2 $vf29, 16(%2)\n\t"            \
                     "lqc2 $vf28, 32(%2)\n\tlqc2 $vf27, 48(%2)\n\t"                                 \
                     "vmulax.xyzw ACC, $vf30, $vf31x\n\tvmadday.xyzw ACC, $vf29, $vf31y\n\t"       \
                     "vmaddaz.xyzw ACC, $vf28, $vf31z\n\tvmaddw.xyzw $vf26, $vf27, $vf31w\n\t"     \
                     "sqc2 $vf26, 0(%0)"                                                           \
                     :                                                                             \
                     : "r"(dst), "r"(src), "r"(m)                                                  \
                     : "memory")

/* Tier 1.5: load the three projected corners into vf22..vf24 and store their face normal. */
#define FACE_NORMAL(dst, a, b, c)                                                                  \
    __asm__ volatile("lqc2 $vf22, 0(%1)\n\tlqc2 $vf23, 0(%2)\n\tlqc2 $vf24, 0(%3)\n\t"             \
                     "vsub.xyz $vf31, $vf23, $vf22\n\tvsub.xyz $vf30, $vf24, $vf22\n\t"            \
                     "vopmula.xyz ACC, $vf31, $vf30\n\tvopmsub.xyz $vf30, $vf30, $vf31\n\t"        \
                     "sqc2 $vf30, 0(%0)"                                                           \
                     :                                                                             \
                     : "r"(dst), "r"((a)), "r"((b)), "r"((c)) NORMAL_PIN(dst)                              \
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

#ifdef PACKED_SIGNED_UV
/* Tier 1.5: STQ of one corner from its signed 4.12 fixed-point mesh UV. */
/* DEBT(REG): retail unpacks the UV through a3, t0 and t1. */
#define CORNER_STQ(vf, k)                                                                          \
    __asm__ volatile("li $9, 4096\n\tlh $7, 0(%1)\n\tlh $8, 2(%1)\n\t"                             \
                     "pextlw $7, $9, $7\n\tpextlw $9, $0, $8\n\tpextlw $7, $9, $7\n\t"             \
                     "qmtc2 $7, $vf31\n\tvitof12.xyzw $vf31, $vf31\n\t"                            \
                     "vmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0(%0)"                    \
                     :                                                                             \
                     : "r"(p), "r"(tri->uv[k])                                                     \
                     : "$7", "$8", "$9", "memory")
#else
/* Tier 1.5: STQ of one corner, its texture coordinates divided by the clip w.
 * DEBT(ORDER): split in two asm statements like CORNER_LIGHT and CORNER_XYZF below. */
#define CORNER_STQ(vf, k)                                                                          \
    st[0] = tri->uv[k][0] * scale;                                                                 \
    st[1] = tri->uv[k][1] * scale;                                                                 \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tvmulw.xyz $vf31, $vf31, $vf" #vf "w" : : "r"(st) : "memory"); \
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(p) : "memory")
#endif

#ifdef PACKED_SIGNED_UV
/* Tier 1.5: RGBA of one corner: the base color with its influence alpha, lit by its normal. */
#define CORNER_LIGHT(normal)                                                                       \
    __asm__ volatile("lqc2 $vf18, 0(%1)\n\tlqc2 $vf31, 0(%2)\n\t"                                  \
                     "vmulax.xyzw ACC, $vf9, $vf18x\n\tvmadday.xyzw ACC, $vf10, $vf18y\n\t"        \
                     "vmaddz.xyzw $vf30, $vf11, $vf18z\n\tvmaxx.xyz $vf30, $vf30, $vf0x\n\t"       \
                     "vmulax.xyzw ACC, $vf13, $vf30x\n\tvmadday.xyzw ACC, $vf14, $vf30y\n\t"       \
                     "vmaddaz.xyzw ACC, $vf15, $vf30z\n\tvmaddw.xyzw $vf30, $vf16, $vf0w\n\t"      \
                     "vmul.xyz $vf31, $vf31, $vf30\n\tvmaxx.xyz $vf31, $vf31, $vf0x\n\t"           \
                     "vminii.xyz $vf31, $vf31, I\n\tvftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 0(%0)" \
                     :                                                                             \
                     : "r"(p), "r"(normal), "r"(color) COLOR_PIN(color)                                \
                     : "memory")

/* Tier 1.5: XYZF2 of one corner with its fog coefficient in w. */
#define CORNER_XYZF(vf, f)                                                                         \
    __asm__ volatile("qmtc2 %1, $vf31\n\tvaddx.w $vf" #vf ", $vf21, $vf31x\n\t"                    \
                     "vftoi4.xyzw $vf31, $vf" #vf "\n\tsqc2 $vf31, 0(%0)"                          \
                     :                                                                             \
                     : "r"(p), "r"(f)                                                              \
                     : "memory")

#else
/* DEBT(ORDER): the float-UV build stores each corner in its own asm statement; the extra statements
 * resize GCSE's hash table so the stack addresses spill in retail's slot order. */
/* Tier 1.5: RGBA of one corner: the base color with its influence alpha, lit by its normal. */
#define CORNER_LIGHT(normal)                                                                       \
    __asm__ volatile("lqc2 $vf18, 0(%1)\n\tlqc2 $vf31, 0(%2)\n\t"                                  \
                     "vmulax.xyzw ACC, $vf9, $vf18x\n\tvmadday.xyzw ACC, $vf10, $vf18y\n\t"        \
                     "vmaddz.xyzw $vf30, $vf11, $vf18z\n\tvmaxx.xyz $vf30, $vf30, $vf0x\n\t"       \
                     "vmulax.xyzw ACC, $vf13, $vf30x\n\tvmadday.xyzw ACC, $vf14, $vf30y\n\t"       \
                     "vmaddaz.xyzw ACC, $vf15, $vf30z\n\tvmaddw.xyzw $vf30, $vf16, $vf0w\n\t"      \
                     "vmul.xyz $vf31, $vf31, $vf30\n\tvmaxx.xyz $vf31, $vf31, $vf0x\n\t"           \
                     "vminii.xyz $vf31, $vf31, I\n\tvftoi0.xyzw $vf31, $vf31"                     \
                     :                                                                             \
                     : "r"(p), "r"(normal), "r"(color) COLOR_PIN(color)                                \
                     : "memory");                                                                  \
    __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(p) : "memory")

/* Tier 1.5: XYZF2 of one corner with its fog coefficient in w. */
#define CORNER_XYZF(vf, f)                                                                         \
    __asm__ volatile("qmtc2 %0, $vf31\n\tvaddx.w $vf" #vf ", $vf21, $vf31x" : : "r"(f) : "memory"); \
    __asm__ volatile("vftoi4.xyzw $vf31, $vf" #vf "\n\tsqc2 $vf31, 0(%0)" : : "r"(p) : "memory")

#endif

#define WRITE_VERTEX(vf, k)                                                                        \
    CORNER_STQ(vf, k);                                                                             \
    p++;                                                                                           \
    color[3] = alpha[tri->vertex[k]];                                                              \
    CORNER_LIGHT(normals[tri->normal[k]]);                                                         \
    p++;                                                                                           \
    CORNER_XYZF(vf, fog[tri->vertex[k]]);                                                          \
    p++

/* One influence centre into object space; the inlined call keeps its own copy of the source. */
static inline void apply_influence(float *dst, float *src, float *m)
{
    TRANSFORM_INFLUENCE(dst, src, m);
}

void DRAW_INFLUENCE_MESH(P1Chr *chr, Mesh *mesh, Matrix model, Matrix normalMatrix, Matrix light,
                         Influence *influences, int count)
{
    Matrix screen, camera, transform, object, lighting;
    Vec st, color, depth;
    int fogColor[4];
    Vec normal;
    Entry *entry;
    void *ch;
    Qword *p;
    Qword *pkt;
    int i, j, k, cnt, next;
#ifndef PACKED_SIGNED_UV
    float scale;
#endif
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected, *worldPoints;
    float *alpha, *fog;
    int left, info;
    int n;

    func_002DA610(0, 0);
    Ch_TextureLoadImage(chr, -1);
    func_0010D4D8(chr, -1);
    func_002DA610(0, 0);
    DEPTH_PARAMS(depth, fogColor);
#ifdef PACKED_SIGNED_UV
    func_002DA610(0, 0);
#endif
    ch = func_002DB6D8(2);

    /* Fog and test registers. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000006;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008005ULL;
    p->d[1] = 14;
    p++;
    p->d[0] = 0x7000D;
    p->d[1] = 71;
    p++;
    p->d[0] = 33;
    p->d[1] = 20;
    p++;
    p->d[0] = 0x31000108;
    p->d[1] = 78;
    p++;
    p->d[0] = 5;
    p->d[1] = 8;
    p++;
    p->d[0] = (long)fogColor[0] | ((long)fogColor[1] << 8) | ((long)fogColor[2] << 16);
    p->d[1] = 61;
    func_002DBA28(ch, 0xF0000000);
    func_002DA610(0, 0);

    /* Setup packet: the TEX0 and ALPHA registers follow per group. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 14;

    /* Prefill both scratchpad banks with the triangle GIF tags. */
    for (j = 0; j < 2; j = next) {
        next = j + 1;
        p = (Qword *)((j & 1) == 0 ? 0x70000100 : 0x70002100);
        p++;
        for (k = TRIANGLES_PER_BANK - 1; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0x303DC00000008003ULL;
            p->d[1] = 0x412;
            p += 10;
        }
    }

#ifndef PACKED_SIGNED_UV
    scale = 1.0f / 4096.0f;
#endif
    PROJECT_MATRICES(screen, camera);
    LIGHT_MATRIX(lighting);
    st[2] = 1.0f;
    st[3] = 0.0f;
    color[0] = 128.0f;
    color[1] = 128.0f;
    color[2] = 128.0f;
    color[3] = 128.0f;
    {
        /* DEBT(REG): retail builds I = 255.0f in a3. */
        register u32 unit __asm__("$7");

        /* DEBT(ORDER): keeps the lui after the vector stores. */
        __asm__ volatile("lui %0, 0x437f" : "=r"(unit));
        VU0_CTC2(21, unit);
    }
    VU0_LQC2(25, 0, depth);
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register u64 guard __asm__("$7") = 0x4580000045800000ULL;
        VU0_QMTC2(20, guard);
    }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    LOAD_ROWS(13, 14, 15, 16, light);

    p = (Qword *)0x70000100;
    p->q = 0;
    p->w[0] = 0x70000000 | (TRIANGLES_PER_BANK * 10);
    /* The projection and influence helpers share four regions of the packet arena. */
    projected = func_001038F8();
    pkt = (Qword *)0x70000100;
    p = (Qword *)0x70000110;
    worldPoints = (Vec *)((u8 *)func_001038F8() + 0x60000);
    info = 0;
    cnt = 0;
    fog = (float *)((u8 *)func_001038F8() + 0xC0000);
    alpha = (float *)((u8 *)func_001038F8() + 0xF0000);
    for (n = 0, entry = mesh->entries; n < mesh->count; entry++, n++) {
        sub = entry->submesh;
        grp = (Group *)((u8 *)sub + sub->group_offset);
        vertices = (Vec *)((u8 *)sub + sub->vertex_offset);
        normals = (Vec *)((u8 *)sub + sub->normal_offset);
        multiply_matrix(object, model, *entry->matrix);
        multiply_matrix(transform, camera, object);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        PROJECT_POINTS(transform, vertices, projected, sub->points, worldPoints, object, fog);
        multiply_matrix(transform, normalMatrix, *entry->matrix);
        multiply_matrix(transform, lighting, transform);
        LOAD_ROWS3(9, 10, 11, transform);
        for (j = 0; j < count; j++) {
            apply_influence(influences[j].transformed, influences[j].position, (float *)object);
        }
        COMPUTE_ALPHA(alpha, worldPoints, sub->points, influences, count);
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            {
                Qword *q = (Qword *)0x70000020;
                q->d[0] = ((u64)grp->tex0[1] << 32) | grp->tex0[0];
                q->d[1] = 6;
                q = (Qword *)0x70000030;
                q->d[0] = ((u64)grp->alpha[1] << 32) | grp->alpha[0];
                q->d[1] = 0x42;
            }
            tri = (Triangle *)(grp + 1);
            func_002DA610(0, 0);
            func_002DBA28(ch, 0xF0000000);
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    FACE_NORMAL(normal, tri->vertex[0] * 16 + (u32)projected,
                                tri->vertex[1] * 16 + (u32)projected, tri->vertex[2] * 16 + (u32)projected);
                    if (normal[2] >= 0.0f) {
                        continue;
                    }
                    {
                        u32 clipped;

                        CLIP_FLAGS(clipped);
                        if (clipped != 0) {
                            continue;
                        }
                    }
                    p++;
                    WRITE_VERTEX(22, 0);
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
                    if (++cnt >= TRIANGLES_PER_BANK) {
                        func_002DA610(0, 0);
                        func_002DBA28(ch, (u32)pkt | 0x80000000);
                        cnt = 0;
                        info ^= 1;
                        p = (Qword *)(info == 0 ? 0x70000100 : 0x70002100);
                        pkt = p;
                        p->q = 0;
                        p->w[0] = 0x70000000 | (TRIANGLES_PER_BANK * 10);
                        p++;
                    }
                }
            }
            if (cnt != 0) {
                pkt->q = 0;
                pkt->w[0] = (cnt * 10) | 0x70000000;
                cnt = 0;
                func_002DA610(0, 0);
                func_002DBA28(ch, (u32)pkt | 0x80000000);
                info ^= 1;
                p = (Qword *)(info == 0 ? 0x70000100 : 0x70002100);
                pkt = p;
                p->q = 0;
                p->w[0] = 0x70000000 | (TRIANGLES_PER_BANK * 10);
                p++;
            }
        }
    }
    func_002DA610(0, 0);
}
