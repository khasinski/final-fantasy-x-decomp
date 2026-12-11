/* Dual-texture textured mesh renderer: like the 9392 normal-mapped renderer, but every visible triangle is
 * emitted twice in one GIF packet, once per texture, with its STQ taken from a different texture matrix
 * (vf5..vf8 and vf9..vf12) and offset (vf17 / vf15). Triangles are back-face and guard-band culled on VU0 and
 * streamed in 20-triangle packets from two alternating scratchpad banks. */
#include "vu0.h"
#include "../../dual_texture_mesh.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

#include "../../textured_mesh_geometry.h"

struct DualTextureMesh {
    u32 unused;
    u16 count;
    u8 pad[10];
    Entry entries[0];
};

extern void *func_001038F8(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, u32);
extern void func_002DA610(int, int);
extern void func_01B03AC0(Matrix, Matrix);
extern void func_01B00CF0(Vec *, Vec *, int);

#include "../../textured_mesh_matrix.h"

/* Tier 1.5: matrix rows into vf5..vf8 or vf9..vf12. */
#define LOAD_ROWS(a, b, c, d, m)                                                                   \
    __asm__ volatile("lqc2 $vf" #a ", 0(%0)\n\tlqc2 $vf" #b ", 16(%0)\n\tlqc2 $vf" #c ", 32(%0)\n\t"  \
                     "lqc2 $vf" #d ", 48(%0)"                                                      \
                     :                                                                             \
                     : "r"(m)                                                                      \
                     : "memory")

/* Tier 1: load the three projected corners into vf22..vf24 and store their face normal. */
#define FACE_NORMAL(dst, a, b, c)                                                                  \
    __asm__ volatile("lqc2 $vf22, 0(%1)\n\tlqc2 $vf23, 0(%2)\n\tlqc2 $vf24, 0(%3)"                  \
                     :                                                                             \
                     : "r"(dst), "r"(a), "r"(b), "r"(c)                                            \
                     : "memory");                                                                  \
    VU0_OP("vsub.xyz $vf31, $vf23, $vf22");                                                        \
    VU0_OP("vsub.xyz $vf30, $vf24, $vf22");                                                        \
    VU0_OP("vopmula.xyz ACC, $vf31, $vf30");                                                       \
    VU0_OP("vopmsub.xyz $vf30, $vf30, $vf31");                                                     \
    VU0_SQC2(30, 0, dst)

/* Tier 1: sign flags of the three corners against the 0..4096 guard band. */
/* DEBT(REG): retail reads the clip flags through a3 and masks them inside the block. */
#define CLIP_FLAGS(flags)                                                                          \
    VU0_OP("vnop");                                                                                \
    VU0_OP("ctc2 $0, $vi16");                                                                      \
    VU0_OP("vsub.xyw $vf30, $vf22, $vf21");                                                        \
    VU0_OP("vsub.xy $vf30, $vf20, $vf22");                                                         \
    VU0_OP("vsub.xyw $vf30, $vf23, $vf21");                                                        \
    VU0_OP("vsub.xy $vf30, $vf20, $vf23");                                                         \
    VU0_OP("vsub.xyw $vf30, $vf24, $vf21");                                                        \
    VU0_OP("vsub.xy $vf30, $vf20, $vf24");                                                         \
    VU0_OP("vnop");                                                                                \
    VU0_OP("vnop");                                                                                \
    VU0_OP("vnop");                                                                                \
    VU0_OP("vnop");                                                                                \
    VU0_OP("vnop");                                                                                \
    __asm__ volatile("cfc2 $7, $vi16\n\tandi %0, $7, 0xc0" : "=r"(flags) : : "$7")

/* Tier 1.5: STQ of one corner for both passes (the second pass is 11 quadwords later). */
#define CORNER_STQ(vf, normal, position)                                                           \
    __asm__ volatile("lqc2 $vf18, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\t"                                  \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n\tvmadday.xyzw ACC, $vf6, $vf18y\n\t"         \
                     "vmaddaz.xyzw ACC, $vf7, $vf18z\n\tvmaddw.xyzw $vf31, $vf8, $vf18w\n\t"       \
                     "vmulax.xyzw ACC, $vf5, $vf30x\n\tvmadday.xyzw ACC, $vf6, $vf30y\n\t"         \
                     "vmaddaz.xyzw ACC, $vf7, $vf30z\n\tvmaddw.xyzw $vf29, $vf8, $vf30w\n\t"       \
                     "vadd.xy $vf31, $vf31, $vf25\n\tvmul.xyzw $vf31, $vf31, $vf19\n\t"            \
                     "vmul.xyzw $vf29, $vf29, $vf16\n\tvadd.xy $vf28, $vf29, $vf17\n\t"            \
                     "vadd.xy $vf28, $vf28, $vf31\n\tvadd.zw $vf28, $vf0, $vf25\n\t"               \
                     "vmulw.xyz $vf28, $vf28, $vf" #vf "w\n\tsqc2 $vf28, 0(%0)\n\t"                \
                     "vmulax.xyzw ACC, $vf9, $vf30x\n\tvmadday.xyzw ACC, $vf10, $vf30y\n\t"        \
                     "vmaddaz.xyzw ACC, $vf11, $vf30z\n\tvmaddw.xyzw $vf29, $vf12, $vf30w\n\t"     \
                     "vmul.xyzw $vf29, $vf29, $vf16\n\tvadd.xy $vf28, $vf29, $vf15\n\t"            \
                     "vadd.xy $vf28, $vf28, $vf31\n\tvmulw.xy $vf28, $vf28, $vf" #vf "w\n\t"       \
                     "sqc2 $vf28, 176(%0)"                                                         \
                     :                                                                             \
                     : "r"(p), "r"(normal), "r"(position)                                          \
                     : "memory")

/* Tier 1.5: XYZF2 of one corner two quadwords after its STQ, for both passes. */
#define CORNER_XYZ(vf)                                                                             \
    p += 2;                                                                                        \
    __asm__ volatile("vadd.z $vf" #vf ", $vf" #vf ", $vf17z\n\tvftoi4.xyzw $vf31, $vf" #vf "\n\t"  \
                     "sqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 176(%0)"                                    \
                     :                                                                             \
                     : "r"(p)                                                                      \
                     : "memory");                                                                  \
    p++

#define WRITE_VERTEX(vf, k) CORNER_STQ(vf, normals[tri->normal[k]], vertices[tri->vertex[k]]); CORNER_XYZ(vf)

static inline void copy_qword(void *dst, const void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void func_01B00D40(void *unused, DualTextureMesh *mesh, Matrix model, Matrix texture, Matrix texture2,
                   u64 tex0, u64 tex1, const MeshColor *color0, const MeshColor *color1,
                   float u0, float v0, float u1, float v1)
{
    Entry *entry;
    int i;
    Matrix screen, camera, transform;
    Vec bias, scale, positionScale;
    Vec normal;
    void *ch;
    Qword *p;
    Qword *pkt;
    int bank = 0;
    int j, k, info, cnt, left, next;
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected;
    Vec *cam;
    Entry *entries = mesh->entries;

    ch = func_002DB6D8(2);
    cam = camera;

    /* Prefill both scratchpad banks with 20 two-pass triangle packets. */
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = (Qword *)((bank & 1) == 0 ? 0x70000000 : 0x70002000);
        p->q = 0;
        p->w[0] = 0x700001CC;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0xB02DC00000008002ULL;
            p->d[1] = 0x04124124126EULL;
            p++;
            p->d[0] = 0x0000008000000042ULL;
            p->d[1] = 0x42;
            p++;
            p->d[0] = tex0;
            p->d[1] = 6;
            p++;
            copy_qword(&p[1], color0);
            copy_qword(&p[4], color0);
            copy_qword(&p[7], color0);
            p += 9;
            p->d[0] = 0x0000008000000048ULL;
            p->d[1] = 0x42;
            p++;
            p->d[0] = tex1;
            p->d[1] = 6;
            p++;
            copy_qword(&p[1], color1);
            copy_qword(&p[4], color1);
            copy_qword(&p[7], color1);
            p += 9;
        }
    }

    func_01B03AC0(screen, cam);
    info = 0;
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = 0.5f;
    scale[1] = 0.5f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    positionScale[0] = 0.0003f;
    positionScale[1] = 0.0003f;
    positionScale[2] = 0.0f;
    positionScale[3] = 0.0f;
    cnt = 0;
    {
        /* DEBT(REG): retail builds I = 255.0f in a3 right before the ctc2. */
        register u32 unit __asm__("$7");

        /* DEBT(ORDER): keeps the lui after the vector stores. */
        __asm__ volatile("lui %0, 0x437f" : "=r"(unit));
        VU0_CTC2(21, unit);
    }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    VU0_LQC2(25, 0, bias);
    VU0_LQC2(19, 0, scale);
    VU0_LQC2(16, 0, positionScale);
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register u64 guard __asm__("$7") = 0x4580000045800000ULL;
        VU0_QMTC2(20, guard);
    }
    LOAD_ROWS(5, 6, 7, 8, texture);
    LOAD_ROWS(9, 10, 11, 12, texture2);
    bias[0] = u0;
    bias[1] = v0;
    scale[0] = u1;
    scale[1] = v1;
    bias[2] = 100.0f;
    scale[2] = 100.0f;
    bias[3] = 0.0f;
    scale[3] = 0.0f;
    VU0_LQC2(17, 0, bias);
    VU0_LQC2(15, 0, scale);

    pkt = (Qword *)0x70000000;
    p = (Qword *)0x70000010;
    for (i = 0, entry = entries; i < mesh->count; entry++, i++) {
        sub = entry->submesh;
        grp = (Group *)((u8 *)sub + sub->group_offset);
        vertices = (Vec *)((u8 *)sub + sub->vertex_offset);
        normals = (Vec *)((u8 *)sub + sub->normal_offset);
        multiply_matrix(transform, model, *entry->matrix);
        multiply_matrix(transform, cam, transform);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        projected = func_001038F8();
        func_01B00CF0(vertices, projected, sub->points);
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            tri = (Triangle *)(grp + 1);
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    FACE_NORMAL(normal, tri->vertex[0] * 16 + (u32)projected,
                                tri->vertex[1] * 16 + (u32)projected, tri->vertex[2] * 16 + (u32)projected);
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
                    p += 3;
                    WRITE_VERTEX(22, 0);
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
                    p += 11;
                    if (++cnt >= 20) {
                        func_002DA610(0, 0);
                        func_002DBA28(ch, (u32)pkt | 0x80000000);
                        cnt = 0;
                        info ^= 1;
                        p = (Qword *)(info == 0 ? 0x70000000 : 0x70002000);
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
                func_002DBA28(ch, (u32)pkt | 0x80000000);
                info ^= 1;
                p = (Qword *)(info == 0 ? 0x70000000 : 0x70002000);
                pkt = p;
                p->q = 0;
                p->w[0] = 0x700001CC;
                p++;
            }
        }
    }
    func_002DA610(0, 0);
}
