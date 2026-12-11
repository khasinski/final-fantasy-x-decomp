/* Textured mesh renderer whose texture coordinates follow the view-space normals: back-face and guard-band culls
 * each triangle on VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks.
 * The including file defines DRAW_TEXTURED_MESH, GET_PROJECTION_MATRICES, PROJECT_VERTICES, MATERIAL_BLEND,
 * MATERIAL_RED, MATERIAL_GREEN and MATERIAL_UV_SCALE. */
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

extern void *func_001038F8(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, u32);
extern void func_002DA610(int, int);
extern void GET_PROJECTION_MATRICES(Matrix, Matrix);
extern void PROJECT_VERTICES(Vec *, Vec *, int);

#include "textured_mesh_matrix.h"

/* Tier 1.5: texture matrix rows into vf5..vf8. */
#define LOAD_TEXTURE_ROWS(m)                                                                       \
    __asm__ volatile("lqc2 $vf5, 0(%0)\n\tlqc2 $vf6, 16(%0)\n\tlqc2 $vf7, 32(%0)\n\tlqc2 $vf8, 48(%0)" \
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

#ifdef MATERIAL_POSITION_SCALE
/* Tier 1.5: STQ of one corner from its view-space normal plus its scaled position. */
#define CORNER_STQ(vf, normal, position)                                                           \
    __asm__ volatile("lqc2 $vf18, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\t"                                  \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n\tvmadday.xyzw ACC, $vf6, $vf18y\n\t"         \
                     "vmaddaz.xyzw ACC, $vf7, $vf18z\n\tvmaddw.xyzw $vf31, $vf8, $vf18w\n\t"       \
                     "vmulax.xyzw ACC, $vf5, $vf30x\n\tvmadday.xyzw ACC, $vf6, $vf30y\n\t"         \
                     "vmaddaz.xyzw ACC, $vf7, $vf30z\n\tvmaddw.xyzw $vf29, $vf8, $vf30w\n\t"       \
                     "vadd.xy $vf31, $vf31, $vf25\n\tvmul.xyzw $vf31, $vf31, $vf19\n\t"            \
                     "vmul.xyzw $vf29, $vf29, $vf16\n\tvadd.xy $vf28, $vf29, $vf17\n\t"            \
                     "vadd.xy $vf28, $vf28, $vf31\n\tvadd.zw $vf28, $vf0, $vf25\n\t"               \
                     "vmulw.xyz $vf28, $vf28, $vf" #vf "w\n\tsqc2 $vf28, 0(%0)"                    \
                     :                                                                             \
                     : "r"(p), "r"(normal), "r"(position)                                          \
                     : "memory")
#define WRITE_VERTEX(vf, k) CORNER_STQ(vf, normals[tri->normal[k]], vertices[tri->vertex[k]]); CORNER_XYZ(vf)
#else
/* Tier 1.5: STQ of one corner from its view-space normal. */
#define CORNER_STQ(vf, normal)                                                                     \
    __asm__ volatile("lqc2 $vf18, 0(%1)\n\t"                                                       \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n\tvmadday.xyzw ACC, $vf6, $vf18y\n\t"         \
                     "vmaddaz.xyzw ACC, $vf7, $vf18z\n\tvmaddw.xyzw $vf31, $vf8, $vf18w\n\t"       \
                     "vadd.xy $vf31, $vf31, $vf25\n\tvmul.xyzw $vf31, $vf31, $vf19\n\t"            \
                     "vadd.xy $vf31, $vf31, $vf17\n\tvadd.z $vf31, $vf0, $vf25\n\t"                \
                     "vmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0(%0)"                    \
                     :                                                                             \
                     : "r"(p), "r"(normal)                                                         \
                     : "memory")
#define WRITE_VERTEX(vf, k) CORNER_STQ(vf, normals[tri->normal[k]]); CORNER_XYZ(vf)
#endif

/* Tier 1.5: XYZF2 of one corner two quadwords after its STQ. */
#define CORNER_XYZ(vf)                                                                             \
    p += 2;                                                                                        \
    __asm__ volatile("vadd.z $vf" #vf ", $vf" #vf ", $vf17z\n\tvftoi4.xyzw $vf31, $vf" #vf "\n\t"  \
                     "sqc2 $vf31, 0(%0)"                                                           \
                     :                                                                             \
                     : "r"(p)                                                                      \
                     : "memory");                                                                  \
    p++

static inline void copy_qword(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

#ifndef MATERIAL_UV_ALPHA_ARGS
#define MATERIAL_UV_ALPHA_ARGS float u, int alpha, float v
#endif
void DRAW_TEXTURED_MESH(int unused, Mesh *mesh, Matrix model, Matrix texture, u64 tex0, MATERIAL_UV_ALPHA_ARGS)
{
    Matrix screen, camera, transform;
    Vec bias, scale;
#ifdef MATERIAL_POSITION_SCALE
    Vec positionScale;
#endif
    u32 color[4];
    Vec normal;
#ifndef DRAW_FIRST_ENTRY_ONLY
    Entry *entries = mesh->entries;
#endif
    Entry *entry;
    void *ch;
    Qword *p;
    Qword *pkt;
#ifdef DRAW_FIRST_ENTRY_ONLY
    /* The first-entry variant fills the banks with j, and declares the entry table and i late, which orders their
     * spill slots as in retail. */
    int j, k, info, cnt, left, next;
    Entry *entries;
    int i;
#else
    int bank = 0;
    int i, j, k, info, cnt, left, next;
#endif
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected;
#ifdef MATERIAL_POSITION_SCALE
#define CAMERA camera
#else
    /* Without the position scale the camera matrix goes through a pointer spilled after the loop copies. */
    Vec *cam;
#define CAMERA cam
#endif

    func_002DA610(0, 0);
    ch = func_002DB6D8(2);

    /* Upload the blend and texture registers. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 14;
    p++;
    p->d[0] = MATERIAL_BLEND;
    p->d[1] = 0x42;
    p++;
    p->d[0] = tex0;
    p->d[1] = 6;
    func_002DBA28(ch, 0xF0000000);
    func_002DA610(0, 0);
#ifndef MATERIAL_POSITION_SCALE
    cam = camera;
#endif
    color[0] = MATERIAL_RED;
    color[1] = MATERIAL_GREEN;
    color[2] = 128;
    color[3] = (int)(alpha << 7) / (int)color[2];

    /* Prefill both scratchpad banks with 20 triangle packets (GIF tag and RGBAQ). */
#ifdef DRAW_FIRST_ENTRY_ONLY
    for (j = 0; j < 2; j = next) {
        next = j + 1;
        p = (Qword *)((j & 1) == 0 ? 0x70000000 : 0x70002000);
#else
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = (Qword *)((bank & 1) == 0 ? 0x70000000 : 0x70002000);
#endif
        p->q = 0;
        p->w[0] = 0x700000C8;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0x302DC00000008003ULL;
            p->d[1] = 0x412;
            copy_qword(&p[2], color);
            copy_qword(&p[5], color);
            copy_qword(&p[8], color);
            p += 10;
        }
    }

    GET_PROJECTION_MATRICES(screen, CAMERA);
    info = 0;
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = MATERIAL_UV_SCALE;
    scale[1] = MATERIAL_UV_SCALE;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
#ifdef MATERIAL_POSITION_SCALE
    positionScale[0] = MATERIAL_POSITION_SCALE;
    positionScale[1] = MATERIAL_POSITION_SCALE;
    positionScale[2] = 0.0f;
    positionScale[3] = 0.0f;
#endif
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
#ifdef MATERIAL_POSITION_SCALE
    /* DEBT(REG): the repeated operand raises the pointer's allocation priority so the bias, position-scale and
     * scale pointers land in the callee-saved registers retail uses. */
    VU0_LQC2_WITH(16, positionScale, positionScale);
#endif
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register u64 guard __asm__("$7") = 0x4580000045800000ULL;
        VU0_QMTC2(20, guard);
    }
    LOAD_TEXTURE_ROWS(texture);
    bias[0] = u;
    bias[1] = v;
    bias[2] = 100.0f;
    bias[3] = 0.0f;
#ifdef MATERIAL_POSITION_SCALE
    /* DEBT(REG): see the position-scale load above. */
    VU0_LQC2_WITH(17, bias, bias);
#else
    VU0_LQC2(17, 0, bias);
#endif

    pkt = (Qword *)0x70000000;
    p = (Qword *)0x70000010;
#ifdef DRAW_FIRST_ENTRY_ONLY
    entries = mesh->entries;
    for (i = 0, entry = entries; i < 1; entry++, i++) {
#else
    for (i = 0, entry = entries; i < mesh->count; entry++, i++) {
#endif
        sub = entry->submesh;
        grp = (Group *)((u8 *)sub + sub->group_offset);
        vertices = (Vec *)((u8 *)sub + sub->vertex_offset);
        normals = (Vec *)((u8 *)sub + sub->normal_offset);
        multiply_matrix(transform, model, *entry->matrix);
        multiply_matrix(transform, CAMERA, transform);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        projected = func_001038F8();
        PROJECT_VERTICES(vertices, projected, sub->points);
#ifdef DRAW_FIRST_ENTRY_ONLY
        /* DEBT(REG): an extra use ranks the projected vertices above the source vertices, as in retail. */
        __asm__ volatile("" : : "r"(projected));
#endif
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
                    p++;
                    WRITE_VERTEX(22, 0);
#ifdef DRAW_FIRST_ENTRY_ONLY
                    /* DEBT(REG): the loop scope weights the last corners' pointer uses so j, the normals and
                     * the vertices get retail's registers. */
                    CORNER_STQ(23, normals[tri->normal[1]], vertices[tri->vertex[1]]);
                    do {
                        CORNER_XYZ(23);
                        WRITE_VERTEX(24, 2);
                    } while (0);
#else
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
#endif
                    if (++cnt >= 20) {
                        func_002DA610(0, 0);
                        func_002DBA28(ch, (u32)pkt | 0x80000000);
                        cnt = 0;
                        info ^= 1;
                        p = (Qword *)(info == 0 ? 0x70000000 : 0x70002000);
                        pkt = p;
                        p->q = 0;
                        p->w[0] = 0x700000C8;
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
                p = (Qword *)(info == 0 ? 0x70000000 : 0x70002000);
                pkt = p;
                p->q = 0;
                p->w[0] = 0x700000C8;
                p++;
            }
        }
    }
    func_002DA610(0, 0);
}
