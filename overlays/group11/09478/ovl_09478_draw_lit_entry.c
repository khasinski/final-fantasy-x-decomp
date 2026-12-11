/* Lit textured mesh renderer for one model part: loads the character's textures, back-face and guard-band culls
 * each triangle on VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks. */
#include "vu0.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

#include "../../p1_overlay.h"
#include "../../textured_mesh_geometry.h"

extern void *func_001038F8(void);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, u32);
extern void func_002DA610(int, int);
extern void func_01B0A440(Matrix, Matrix);
extern void func_01B0A5F0(Matrix);
extern void func_01B050F8(Vec *, Vec *, int);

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

/* Tier 1.5: STQ of one corner, its texture coordinates divided by the clip w. */
#define CORNER_STQ(vf)                                                                             \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tvmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0(%0)" \
                     :                                                                             \
                     : "r"(p), "r"(st)                                                             \
                     : "memory")

/* Tier 1.5: RGBA of one corner lit by its normal. */
#define CORNER_LIGHT(normal)                                                                       \
    __asm__ volatile("lqc2 $vf18, 0(%1)\n\t"                                                       \
                     "vmulax.xyzw ACC, $vf9, $vf18x\n\tvmadday.xyzw ACC, $vf10, $vf18y\n\t"        \
                     "vmaddz.xyzw $vf30, $vf11, $vf18z\n\tvmaxx.xyz $vf30, $vf30, $vf0x\n\t"       \
                     "vmulax.xyzw ACC, $vf13, $vf30x\n\tvmadday.xyzw ACC, $vf14, $vf30y\n\t"       \
                     "vmaddaz.xyzw ACC, $vf15, $vf30z\n\tvmaddw.xyzw $vf30, $vf16, $vf0w\n\t"      \
                     "vmul.xyzw $vf30, $vf30, $vf19\n\tvmaxx.xyz $vf30, $vf30, $vf0x\n\t"          \
                     "vminii.xyz $vf30, $vf30, I\n\tvftoi0.xyzw $vf30, $vf30\n\tsqc2 $vf30, 0(%0)" \
                     :                                                                             \
                     : "r"(p), "r"(normal)                                                         \
                     : "memory")

/* Tier 1.5: XYZF2 of one corner. */
#define CORNER_XYZ(vf)                                                                             \
    __asm__ volatile("vftoi4.xy $vf31, $vf" #vf "\n\tvftoi0.zw $vf31, $vf" #vf "\n\tsqc2 $vf31, 0(%0)" \
                     :                                                                             \
                     : "r"(p)                                                                      \
                     : "memory")

#define WRITE_VERTEX(vf, k)                                                                        \
    st[0] = tri->uv[k][0] * scale;                                                      \
    st[1] = tri->uv[k][1] * scale;                                                      \
    CORNER_STQ(vf);                                                                                \
    p++;                                                                                           \
    CORNER_LIGHT(normals[tri->normal[k]]);                                                         \
    p->w[3] = opacity;                                                                             \
    p++;                                                                                           \
    CORNER_XYZ(vf);                                                                                \
    p++

void func_01B05138(P1Chr *chr, Entry *entry, Matrix model, Matrix normalMatrix, Matrix light, int alpha)
{
    Matrix screen, camera, transform, lighting;
    Vec st, color;
    Vec normal;
    void *ch;
    Qword *p;
    Qword *pkt;
    int full;
    float scale;
    int opacity;
    int bank = 0;
    int j, k, left, info, cnt, next;
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected;

    Ch_TextureSetImageBase(chr, -1, 15360);
    Ch_TextureSetClutBase(chr, -1, 12000);
    Ch_TextureLoadImage(chr, -1);
    func_0010D4D8(chr, -1);

    /* Setup packet: the TEX0 and ALPHA registers follow per group. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 14;

    /* Prefill both scratchpad banks with 20 triangle GIF tags. */
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = (Qword *)((bank & 1) == 0 ? 0x70000100 : 0x70002100);
        p->q = 0;
        p->w[0] = 0x700000C8;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0x300DC00000008003ULL;
            p->d[1] = 0x512;
            p += 10;
        }
    }

    scale = 1.0f / 4096.0f;
    ch = func_002DB6D8(2);
    info = 0;
    cnt = 0;
    func_01B0A440(screen, camera);
    func_01B0A5F0(lighting);
    full = 128;
    /* DEBT(TYPE): the narrowing cast gives the divide-by-zero trap its own copy of 128, as in retail. */
    opacity = (int)(alpha << 7) / (int)(short)full;
    st[2] = 1.0f;
    st[3] = 0.0f;
    {
        /* DEBT(REG): retail builds I = 255.0f in a3. */
        register u32 unit __asm__("$7");

        /* DEBT(ORDER): keeps the lui after the stores around it. */
        __asm__ volatile("lui %0, 0x437f" : "=r"(unit));
        VU0_CTC2(21, unit);
    }
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register u64 guard __asm__("$7") = 0x4580000045800000ULL;
        VU0_QMTC2(20, guard);
    }
    VU0_OP("vsub.xyzw $vf21, $vf0, $vf0");
    LOAD_ROWS(13, 14, 15, 16, light);
    color[0] = 128.0f;
    color[1] = 128.0f;
    color[2] = 128.0f;
    color[3] = 128.0f;
    VU0_LQC2(19, 0, color);

    pkt = (Qword *)0x70000100;
    p = (Qword *)0x70000110;
    sub = entry->submesh;
    grp = (Group *)((u8 *)sub + sub->group_offset);
    vertices = (Vec *)((u8 *)sub + sub->vertex_offset);
    normals = (Vec *)((u8 *)sub + sub->normal_offset);
    multiply_matrix(transform, model, *entry->matrix);
    multiply_matrix(transform, camera, transform);
    multiply_matrix(transform, screen, transform);
    VU0_LOAD_MATRIX_ROWS(transform);
    projected = func_001038F8();
    func_01B050F8(vertices, projected, sub->points);
    multiply_matrix(transform, normalMatrix, *entry->matrix);
    multiply_matrix(transform, lighting, transform);
    LOAD_ROWS3(9, 10, 11, transform);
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
                WRITE_VERTEX(23, 1);
                WRITE_VERTEX(24, 2);
                if (++cnt >= 20) {
                    func_002DA610(0, 0);
                    func_002DBA28(ch, (u32)pkt | 0x80000000);
                    cnt = 0;
                    info ^= 1;
                    p = (Qword *)(info == 0 ? 0x70000100 : 0x70002100);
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
            p = (Qword *)(info == 0 ? 0x70000100 : 0x70002100);
            pkt = p;
            p->q = 0;
            p->w[0] = 0x700000C8;
            p++;
        }
    }
    func_002DA610(0, 0);
}
