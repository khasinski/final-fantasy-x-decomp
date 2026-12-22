#include "ffx/dma_channel.h"
/* Textured mesh renderer whose texture coordinates follow the view-space normals: back-face and guard-band culls
 * each triangle on VU0 and streams 20-triangle GIF packets from two alternating scratchpad banks. Unlike the
 * shared overlays/draw_animated_uv_mesh.inc.c it has no UV scroll offset, keeps the UV scale in vf12 and packs
 * XYZ2 with separate fixed-point conversions for xy and zw. */
#include "vu0.h"

typedef unsigned long u64;
typedef float Vec[4];
typedef Vec Matrix[4];

#include "../../textured_mesh_geometry.h"

extern void effect_copy_screen_camera_mtx(Matrix, Matrix);
extern void vu0_project_points(Vec *, Vec *, int);

#include "../../textured_mesh_matrix.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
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

/* Tier 1.5: STQ of one corner from its view-space normal. */
#define CORNER_STQ(vf, normal)                                                                     \
    __asm__ volatile("lqc2 $vf18, 0(%1)\n\t"                                                       \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n\tvmadday.xyzw ACC, $vf6, $vf18y\n\t"         \
                     "vmaddaz.xyzw ACC, $vf7, $vf18z\n\tvmaddw.xyzw $vf31, $vf8, $vf18w\n\t"       \
                     "vadd.xy $vf31, $vf31, $vf25\n\tvmul.xyzw $vf31, $vf31, $vf12\n\t"            \
                     "vadd.z $vf31, $vf0, $vf25\n\t"                                               \
                     "vmulw.xyz $vf31, $vf31, $vf" #vf "w\n\tsqc2 $vf31, 0(%0)"                    \
                     :                                                                             \
                     : "r"(p), "r"(normal)                                                         \
                     : "memory")

/* Tier 1.5: XYZ2 of one corner two quadwords after its STQ. */
#define CORNER_XYZ(vf)                                                                             \
    p += 2;                                                                                        \
    __asm__ volatile("vftoi4.xy $vf31, $vf" #vf "\n\tvftoi0.zw $vf31, $vf" #vf "\n\t"              \
                     "sqc2 $vf31, 0(%0)"                                                           \
                     :                                                                             \
                     : "r"(p)                                                                      \
                     : "memory");                                                                  \
    p++

#define WRITE_VERTEX(vf, k) CORNER_STQ(vf, normals[tri->normal[k]]); CORNER_XYZ(vf)

static inline void copy_qword(void *dst, void *src)
{
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc keeps sp+192/sp+208 in s4/s1 and a1 spill at 284(sp) (merging swaps s1/s4 and moves spill to 276(sp)). */
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void func_01B00CE8(struct Chr *unused, MdcHdr *mesh, Matrix model, Matrix texture, u64 tex0, int alpha)
{
    Matrix screen, camera, transform;
    Vec bias, scale;
    u32 color[4];
    Vec normal;
    MdcModelEntry *entries = mesh->entries;
    MdcModelEntry *entry;
    DmaChannel *ch;
    Qword *p;
    Qword *pkt;
    int bank = 0;
    int i, j, k, info, cnt, left, next;
    Submesh *sub;
    Group *grp;
    Triangle *tri;
    Vec *vertices, *normals, *projected;

    ch = sceDmaGetChan(2);

    /* Upload the blend and texture registers. */
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 14;
    p++;
    p->d[0] = 0x0000008000000048ULL;
    p->d[1] = 0x42;
    p++;
    p->d[0] = tex0;
    p->d[1] = 6;
    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);
    color[0] = 128;
    color[1] = 128;
    color[2] = 128;
    color[3] = (int)(alpha << 7) / (int)color[2];

    /* Prefill both scratchpad banks with 20 triangle packets (GIF tag and RGBAQ). */
    for (; bank < 2; bank = next) {
        next = bank + 1;
        p = (bank & 1) == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
        p->q = 0;
        p->w[0] = 0x700000C8;
        p++;
        for (k = 19; k >= 0; k--) {
            p->q = 0;
            p->d[0] = 0x302DC00000008003ULL;
            p->d[1] = 0x512;
            copy_qword(&p[2], color);
            copy_qword(&p[5], color);
            copy_qword(&p[8], color);
            p += 10;
        }
    }

    effect_copy_screen_camera_mtx(screen, camera);
    info = 0;
    bias[0] = 1.0f;
    bias[1] = 1.0f;
    bias[2] = 1.0f;
    bias[3] = 0.0f;
    scale[0] = 0.5f;
    scale[1] = 0.5f;
    scale[2] = 0.0f;
    scale[3] = 0.0f;
    cnt = 0;
    {
        /* DEBT(REG): retail builds I = 255.0f in a3 right before the ctc2. */
        register u32 unit __asm__("$7");

        /* DEBT(ORDER): keeps the lui after the vector stores. */
        __asm__ volatile("lui %0, 0x437f" : "=r"(unit));
        __asm__ volatile("ctc2 %0, $vi21" : : "r"(unit));
    }
    __asm__ volatile("vsub.xyzw $vf21, $vf0, $vf0");
    __asm__ volatile("lqc2 $vf25, 0(%0)" : : "r"(bias) : "memory");
    __asm__ volatile("lqc2 $vf12, 0(%0)" : : "r"(scale) : "memory");
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register u64 guard __asm__("$7") = 0x4580000045800000ULL;
        __asm__ volatile("qmtc2 %0, $vf20" : : "r"(guard));
    }
    LOAD_TEXTURE_ROWS(texture);

    pkt = (Qword *)0x70000000;
    p = (Qword *)0x70000010;
    for (i = 0, entry = entries; i < mesh->count; entry++, i++) {
        sub = meshPart(entry);
        grp = meshGroups(sub);
        vertices = meshVertices(sub);
        normals = meshNormals(sub);
        multiply_matrix(transform, model, entry->mat);
        multiply_matrix(transform, camera, transform);
        multiply_matrix(transform, screen, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        projected = Sg_PacketGetPtr();
        vu0_project_points(vertices, projected, sub->points);
        for (left = sub->faces; left > 0; left -= grp->count, grp = (Group *)tri) {
            tri = (Triangle *)(grp + 1);
            if (grp->kind == 16) {
                for (j = 0; j < grp->count; j++, tri++) {
                    /* DEBT(ORDER): pointer indexing (&projected[tri->vertex[k]]) flips addu operand order with sll. */
                    FACE_NORMAL(normal, tri->vertex[0] * 16 + (uptr)projected,
                                tri->vertex[1] * 16 + (uptr)projected, tri->vertex[2] * 16 + (uptr)projected);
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
                        sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                        cnt = 0;
                        info ^= 1;
                        p = info == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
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
                sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(pkt));
                info ^= 1;
                p = info == 0 ? (Qword *)0x70000000 : (Qword *)0x70002000;
                pkt = p;
                p->q = 0;
                p->w[0] = 0x700000C8;
                p++;
            }
        }
    }
    func_002DA610(0, 0);
}
