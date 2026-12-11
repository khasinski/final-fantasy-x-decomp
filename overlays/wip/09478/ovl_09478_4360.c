/* Two-pass environment-mapped mesh renderer for one model part: back-face and guard-band culls each triangle on
 * VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks. The first pass maps the texture by
 * the direction from the model origin to each vertex and shades it by the length of the lit normal; the second pass
 * maps a second texture by the squared view-space normal. */
#include "vu0.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

#include "../../textured_mesh_geometry.h"

extern void *func_001038F8(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, u32);
extern void func_002DA610(int, int);
extern void func_002DD128(void *);
extern u64 *op_oef2_a_get(void *, int, int);
extern char D_01B167A0[];
extern void func_01B0A440(Matrix, Matrix);
extern void func_01B04320(Vec *, Vec *, int);

#include "../../textured_mesh_matrix.h"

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

/* Tier 1.5: perspective transform of one point by a matrix, kept in vf17. */
#define ORIGIN_POINT(m, v)                                                                         \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tlqc2 $vf30, 16(%0)\n\t"                                 \
                     "lqc2 $vf29, 32(%0)\n\tlqc2 $vf28, 48(%0)\n\tlqc2 $vf27, 0(%1)\n\t"           \
                     "vmulax.xyzw ACC, $vf31, $vf27x\n\tvmadday.xyzw ACC, $vf30, $vf27y\n\t"       \
                     "vmaddaz.xyzw ACC, $vf29, $vf27z\n\tvmaddw.xyzw $vf27, $vf28, $vf27w\n\t"     \
                     "vdiv Q, $vf0w, $vf27w\n\tvwaitq\n\tvmulq.xyz $vf17, $vf27, Q"                \
                     :                                                                             \
                     : "r"(m), "r"(v)                                                              \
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

/* Tier 1.5: one corner of both passes: the environment STQ and the shade of the first pass, the normal STQ of the
 * second pass (the lit normal is in vf18, the projected corner in vf<vf>). */
#define ENV_CORNER(vf, vertex)                                                                     \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\t"                                                      \
                     "vmulax.xyzw ACC, $vf5, $vf31x\n\tvmadday.xyzw ACC, $vf6, $vf31y\n\t"        \
                     "vmaddaz.xyzw ACC, $vf7, $vf31z\n\tvmaddw.xyzw $vf30, $vf8, $vf31w\n\t"      \
                     "vdiv Q, $vf0w, $vf30w\n\tvwaitq\n\tvmulq.xyz $vf30, $vf30, Q\n\t"           \
                     "vsub.xyz $vf30, $vf30, $vf17\n\tsqc2 $vf30, 0(%0)"                           \
                     :                                                                             \
                     : "r"(tmp), "r"(vertex)                                                       \
                     : "memory");                                                                  \
    __asm__ volatile("lqc2 $vf31, 0(%0)\n\tvmul.xyz $vf30, $vf31, $vf31\n\t"                      \
                     "vaddy.x $vf30, $vf30, $vf30y\n\tvaddz.x $vf30, $vf30, $vf30z\n\t"           \
                     "vsqrt Q, $vf30x\n\tvwaitq\n\tvaddq.x $vf30, $vf0, Q\n\t"                     \
                     "vdiv Q, $vf0w, $vf30x\n\tvwaitq\n\tvmulq.xyz $vf29, $vf31, Q\n\t"            \
                     "sqc2 $vf29, 0(%0)"                                                           \
                     :                                                                             \
                     : "r"(tmp)                                                                    \
                     : "memory");                                                                  \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\t"                                                      \
                     "vadd.xy $vf31, $vf31, $vf25\n\tvmul.xyzw $vf31, $vf31, $vf16\n\t"           \
                     "vadd.z $vf31, $vf0, $vf25\n\tvmulw.xyz $vf31, $vf31, $vf" #vf "w\n\t"       \
                     "sqc2 $vf31, 0(%0)\n\t"                                                      \
                     "vmulax.xyzw ACC, $vf9, $vf18x\n\tvmadday.xyzw ACC, $vf10, $vf18y\n\t"       \
                     "vmaddz.xyzw $vf31, $vf11, $vf18z\n\tvmul.xyz $vf30, $vf31, $vf31\n\t"       \
                     "vaddy.x $vf30, $vf30, $vf30y\n\tvsqrt Q, $vf30x\n\tvwaitq\n\t"              \
                     "vaddq.w $vf30, $vf21, Q\n\tvsub.w $vf31, $vf0, $vf30\n\t"                   \
                     "vadd.xyz $vf31, $vf0, $vf25\n\tvmul.xyzw $vf31, $vf31, $vf19\n\t"           \
                     "vmaxx.xyzw $vf31, $vf31, $vf0x\n\tvminii.xyzw $vf31, $vf31, I\n\t"          \
                     "vftoi0.xyzw $vf31, $vf31\n\tsqc2 $vf31, 16(%0)\n\t"                         \
                     "vmulax.xyzw ACC, $vf12, $vf18x\n\tvmadday.xyzw ACC, $vf13, $vf18y\n\t"      \
                     "vmaddaz.xyzw ACC, $vf14, $vf18z\n\tvmaddw.xyzw $vf31, $vf15, $vf18w\n\t"    \
                     "vmul.xyz $vf31, $vf31, $vf31\n\tvadd.xy $vf30, $vf31, $vf25\n\t"            \
                     "vmul.xyzw $vf30, $vf30, $vf26\n\tvadd.z $vf30, $vf0, $vf25\n\t"             \
                     "vmulw.xyz $vf30, $vf30, $vf" #vf "w\n\tsqc2 $vf30, 160(%0)"                 \
                     :                                                                             \
                     : "r"(p), "r"(tmp)                                                            \
                     : "memory")

/* Tier 1.5: XYZF2 of one corner into both passes. */
#define CORNER_XYZ(vf)                                                                             \
    __asm__ volatile("vftoi4.xyzw $vf31, $vf" #vf "\n\tsqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 160(%0)"   \
                     :                                                                             \
                     : "r"(p)                                                                      \
                     : "memory")

#define WRITE_VERTEX(vf, k)                                                                        \
    VU0_LQC2(18, 0, normals[tri->normal[k]]);                                                      \
    ENV_CORNER(vf, vertices[tri->vertex[k]]);                                                      \
    p += 2;                                                                                        \
    CORNER_XYZ(vf);                                                                                \
    p++

static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void func_01B04360(int unused, Entry *entry, Matrix normalMatrix, Matrix model, Matrix envMatrix, Matrix texture,
                   u64 tex0, int alpha, float shade)
{
    Matrix view, screen, camera, transform;
    Vec v, scale, tmp;
    u32 color[4];
    Vec normal;
    void *ch;
    Vec *vertices, *normals, *projected;
    Qword *p;
    Qword *pkt;
    u64 tex;
    int j, k, left, info, cnt, next;
    float *row2 = model[2], *origin = model[3];
    int bank = 0;
    Submesh *sub;
    Group *grp;
    Triangle *tri;

    func_002DA610(0, 0);
    ch = func_002DB6D8(2);

    /* Setup packet: ALPHA and the first texture. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p = (Qword *)0x70000010;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 14;
    p = (Qword *)0x70000020;
    p->d[0] = 0x0000008000000048ULL;
    p->d[1] = 0x42;
    p = (Qword *)0x70000030;
    p->d[0] = tex0;
    p->d[1] = 6;
    func_002DBA28(ch, 0xF0000000);
    func_002DA610(0, 0);

    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = (int)(alpha << 7) / (int)color[2];
    tex = *op_oef2_a_get(D_01B167A0, 2, 5);

    /* Prefill both scratchpad banks with 20 two-pass triangle packets. */
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = (Qword *)((bank & 1) == 0 ? 0x70000000 : 0x70002000);
        p->q = 0;
        p->w[0] = 0x700001A4;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0xA02DC00000008002ULL;
            p->d[1] = 0x4124124126ULL;
            p++;
            p->d[0] = tex0;
            p->d[1] = 6;
            p++;
            copy_qword(&p[1], color);
            copy_qword(&p[4], color);
            copy_qword(&p[7], color);
            p += 9;
            p->d[0] = tex;
            p->d[1] = 6;
            p++;
            copy_qword(&p[1], color);
            copy_qword(&p[4], color);
            copy_qword(&p[7], color);
            p += 9;
        }
    }

    info = 0;
    func_002DD128(view);
    cnt = 0;
    func_01B0A440(screen, camera);
    v[0] = 1.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;
    scale[0] = 2.0f;
    scale[1] = 2.0f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    {
        /* DEBT(REG): retail builds I = 255.0f in a3 right before the ctc2. */
        register u32 unit __asm__("$7");

        /* DEBT(ORDER): keeps the lui after the vector stores. */
        __asm__ volatile("lui %0, 0x437f" : "=r"(unit));
        VU0_CTC2(21, unit);
    }
    __asm__ volatile("vsub.xyzw $vf21, $vf0, $vf0\n\tlqc2 $vf25, 0(%0)\n\tlqc2 $vf16, 0(%1)" : : "r"(v), "r"(scale) : "memory");
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register u64 guard __asm__("$7") = 0x4580000045800000ULL;
        VU0_QMTC2(20, guard);
    }

    pkt = (Qword *)0x70000000;
    p = (Qword *)0x70000010;
    sub = entry->submesh;
    grp = (Group *)((u8 *)sub + sub->group_offset);
    vertices = (Vec *)((u8 *)sub + sub->vertex_offset);
    normals = (Vec *)((u8 *)sub + sub->normal_offset);
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(transform[0]), "r"(model[0]) : "$7", "memory");
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(transform[1]), "r"(model[1]) : "$7", "memory");
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(transform[2]), "r"(row2) : "$7", "memory");
    transform[3][0] = 0.0f;
    transform[3][1] = 0.0f;
    transform[3][2] = 0.0f;
    transform[3][3] = 1.0f;
    ORIGIN_POINT(transform, origin);
    __asm__ volatile("" : : "r"(vertices));
    multiply_matrix(transform, transform, *entry->matrix);
    LOAD_ROWS(5, 6, 7, 8, transform);
    v[0] = 128.0f;
    v[1] = 128.0f;
    v[2] = 128.0f;
    v[3] = shade;
    multiply_matrix(transform, envMatrix, *entry->matrix);
    multiply_matrix(transform, camera, transform);
    LOAD_ROWS3(9, 10, 11, transform);
    VU0_LQC2(19, 0, v);
    multiply_matrix(transform, normalMatrix, *entry->matrix);
    multiply_matrix(transform, camera, transform);
    multiply_matrix(transform, screen, transform);
    LOAD_ROWS(1, 2, 3, 4, transform);
    v[0] = 0.5f;
    v[1] = 0.5f;
    v[2] = 0.0f;
    v[3] = 0.0f;
    /* The fourth texture row repeats the third, as in retail. */
    __asm__ volatile("lqc2 $vf12, 0(%0)\n\tlqc2 $vf13, 16(%0)\n\tlqc2 $vf14, 32(%0)\n\tlqc2 $vf15, 32(%0)"
                     :
                     : "r"(texture)
                     : "memory");
    VU0_LQC2(26, 0, v);
    projected = func_001038F8();
    func_01B04320(vertices, projected, sub->points);
    for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
        tri = (Triangle *)(grp + 1);
        if (grp->kind == 16) {
            for (j = 0; j < grp->count; j++, tri++) {
                FACE_NORMAL(normal, tri->vertex[0] * 16 + (u32)projected, tri->vertex[1] * 16 + (u32)projected,
                            tri->vertex[2] * 16 + (u32)projected);
                if (normal[2] > 0.0f) {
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
                WRITE_VERTEX(22, 0);
                WRITE_VERTEX(23, 1);
                WRITE_VERTEX(24, 2);
                p += 10;
                if (++cnt >= 20) {
                    func_002DA610(0, 0);
                    func_002DBA28(ch, (u32)pkt | 0x80000000);
                    cnt = 0;
                    info ^= 1;
                    p = (Qword *)(info == 0 ? 0x70000000 : 0x70002000);
                    pkt = p;
                    p->q = 0;
                    p->w[0] = 0x700001A4;
                    p++;
                }
            }
        }
        if (cnt != 0) {
            pkt->q = 0;
            pkt->w[0] = (cnt * 21) | 0x70000000;
            cnt = 0;
            func_002DA610(0, 0);
            func_002DBA28(ch, (u32)pkt | 0x80000000);
            info ^= 1;
            p = (Qword *)(info == 0 ? 0x70000000 : 0x70002000);
            pkt = p;
            p->q = 0;
            p->w[0] = 0x700001A4;
            p++;
        }
    }
    func_002DA610(0, 0);
}
