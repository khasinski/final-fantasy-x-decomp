#include "common.h"
#include "textured_mesh_matrix.h"
#include "vu0.h"
typedef float Vec[4] __attribute__((aligned(16)));
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} Word;
#include "textured_mesh_geometry.h"
#include "../p1_overlay.h"

extern int func_002DA610(int, int);
extern int Sg_PacketGetPtr(void);
extern u32 *func_002DB6D8(int);
extern void func_002DBA28(void *, int);
extern void DEPTH_PARAMS(Vec, int *);
extern void PROJECT_MATRICES(Matrix, Matrix);
extern void LIGHT_MATRIX(Matrix);
extern void PROJECT_POINTS(Matrix, Vec *, Vec *, int, Vec *, Matrix, float *);
extern void CHARACTER_POSITION(int, Vec, int);
extern float CHARACTER_HEIGHT(int);
#define BASE ((Word *)0x70000000)
static inline Word *bank(int n) { return (Word *)(n ? 0x70002100 : 0x70000100); }
/* DEBT(REG): retail addresses the TEX0/ALPHA header quadwords through a3. */
#define ad(w, val, reg)                                                                                            \
    {                                                                                                              \
        register Word *header __asm__("$7") = (w);                                                                 \
        header->d[0] = (val);                                                                                      \
        header->d[1] = (reg);                                                                                      \
    }
#define kick(ch, w)                                                                                                    \
    {                                                                                                                  \
        func_002DA610(0, 0);                                                                                           \
        func_002DBA28(ch, (u32)(w) | 0x80000000);                                                                      \
    }
#define CLIP(f)                                                                                                        \
    VU0_OP("vsub.xyw $vf30,$vf" #f ",$vf21");                                                                          \
    VU0_OP("vsub.xy $vf30,$vf20,$vf" #f)
/* Tier 1.5: blend the neutral (vf5) and target (vf6) colors by weight into output. */
static inline void blend_vertex_color(Vec output, float weight)
{
    union { float value; u32 bits; } factor;
    factor.value = weight;
    __asm__ volatile("qmtc2 %0, $vf31\n\tvaddw.x $vf30, $vf0, $vf0w\n\tvsub.x $vf29, $vf30, $vf31\n\t"
                     "vmulax.xyzw ACC, $vf6, $vf31x\n\tvmaddx.xyzw $vf28, $vf5, $vf29x\n\tsqc2 $vf28, 0(%1)"
                     :
                     : "r"(factor.bits), "r"(output)
                     : "memory");
}
/* A 28-byte triangle holds position indices at +0, UV pairs at +8, and normal indices at +0x14. */
#define WRITE_VERTEX(f, k)                                                                                                    \
    {                                                                                                                  \
        float y = worldPoints[face->vertex[k]][1];                                    \
        if (y < progress) {                                                               \
            vertical.values.heightOrDelta = progress - y;                                                   \
            if (vertical.values.heightOrDelta < vertical.values.band) {                                                        \
                float fraction = vertical.values.heightOrDelta * rate;                                         \
                blend_vertex_color(color, (1.0f - fraction) * 0.0f + fade * fraction);  \
            } else {                                                                   \
                blend_vertex_color(color, fade);                                       \
            }                                                                          \
        } else {                                                                       \
            blend_vertex_color(color, 0.0f);                                           \
        }                                                                              \
        st[0] = face->uv[k][0] * uvScale;                                                                        \
        st[1] = face->uv[k][1] * uvScale;                                                                        \
        VU0_LQC2(31, 0, st);                                                                                           \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #f "w");                                                                    \
        VU0_SQC2(31, 0, out);                                                                                          \
        out++;                                                                                                         \
        VU0_LQC2(18, 0, normals[face->normal[k]]);                                                                     \
        VU0_LQC2(31, 0, color);                                                                                        \
        VU0_OP("vmulax.xyzw ACC,$vf9,$vf18x");                                                                         \
        VU0_OP("vmadday.xyzw ACC,$vf10,$vf18y");                                                                       \
        VU0_OP("vmaddz.xyzw $vf30,$vf11,$vf18z");                                                                      \
        VU0_OP("vmaxx.xyz $vf30,$vf30,$vf0x");                                                                         \
        VU0_OP("vmulax.xyzw ACC,$vf13,$vf30x");                                                                        \
        VU0_OP("vmadday.xyzw ACC,$vf14,$vf30y");                                                                       \
        VU0_OP("vmaddaz.xyzw ACC,$vf15,$vf30z");                                                                       \
        VU0_OP("vmaddw.xyzw $vf30,$vf16,$vf0w");                                                                       \
        VU0_OP("vmul.xyz $vf31,$vf31,$vf30");                                                                          \
        VU0_OP("vmaxx.xyz $vf31,$vf31,$vf0x");                                                                         \
        VU0_OP("vminii.xyz $vf31,$vf31,I");                                                                            \
        VU0_OP("vftoi0.xyzw $vf31,$vf31");                                                                             \
        VU0_SQC2(31, 0, out);                                                                                          \
        out++;                                                                                                         \
        /* Tier 1.5: XYZF2 with the vertex fog in w. */                                                               \
        __asm__ volatile("qmtc2 %0, $vf31\n\tvaddx.w $vf" #f ", $vf21, $vf31x\n\tvftoi4.xyzw $vf31, $vf" #f "\n\t"       \
                         "sqc2 $vf31, 0(%1)"                                                                            \
                         :                                                                                              \
                         : "r"(fog[face->vertex[k]]), "r"(out)                                                          \
                         : "memory");                                                                                   \
        out++;                                                                                                         \
    }

void DRAW_HEIGHT_BAND_MESH(P1Chr *character, Mesh *mesh, Matrix world, Matrix normal, Matrix light, Vec targetColor, float progress, float fade) {
    Matrix projection, view, transform, object, lighting;
    Vec st, color, neutral;
    union {
        Vec position;
        struct { float heightOrDelta, originY, band; } values;
    } vertical;
    Vec depth;
    /* The height query returns Ch_GetFixHeight(character) * Ch_GetScaleY(character). */
    float rate, uvScale;
    int fogColor[4];
    Vec cross;
    int i = 0, j, next, slot;
    void *ch;
    Vec *normals, *projected, *worldPoints;
    float *fog;
    int which, num;
    Word *out, *base;
    Entry *entries = mesh->entries;
    func_002DA610(0, 0);
    Ch_TextureLoadImage(character, -1);
    func_0010D4D8(character, -1);
    func_002DA610(0, 0);
    DEPTH_PARAMS(depth, fogColor);
    ch = func_002DB6D8(2);
    out = BASE;
    out->q = 0;
    out->w[0] = 0x70000006;
    out++;
    out->q = 0;
    out->d[0] = 0x1000000000008005UL;
    out->d[1] = 14;
    out++;
    out->d[0] = 0x7000d;
    out->d[1] = 71;
    out++;
    out->d[0] = 33;
    out->d[1] = 20;
    out++;
    out->d[0] = 0x31000108;
    out->d[1] = 78;
    out++;
    out->d[0] = 5;
    out->d[1] = 8;
    out++;
    out->d[0] = (long)fogColor[0] | ((unsigned long)(long)fogColor[1] << 8) | ((unsigned long)(long)fogColor[2] << 16);
    out->d[1] = 61;
    func_002DBA28(ch, 0xf0000000);
    func_002DA610(0, 0);
    out = BASE;
    out->q = 0;
    out->w[0] = 0x70000003;
    out++;
    out->q = 0;
    out->d[0] = 0x1000000000008002UL;
    out->d[1] = 14;
    /* Each bank holds 40 GIFtags with room for three ST/RGBAQ/XYZF vertices after each tag. */
    for (; i < 2; i = next) {
        next = i + 1;
        out = (Word *)((i & 1) == 0 ? 0x70000100 : 0x70002100);
        out++;
        for (slot = 39; slot >= 0; slot--) {
            out->q = 0;
            out->d[0] = 0x303dc00000008003UL;
            out->d[1] = 0x412;
            out += 10;
        }
    }
    PROJECT_MATRICES(projection, view);
    uvScale = 1.0f / 4096.0f;
    CHARACTER_POSITION(0, vertical.position, 2);
    vertical.values.heightOrDelta = CHARACTER_HEIGHT(0);
    vertical.values.band = vertical.values.heightOrDelta * 0.1f;
    progress = vertical.values.originY + ((1.0f - progress) * -4.0f + (vertical.values.heightOrDelta + 4.0f) * progress);
    rate = (1.f - fade) * 0.0f + (1.0f / vertical.values.band) * fade;
    LIGHT_MATRIX(lighting);
    st[2] = 1.0f;
    st[3] = 0;
    neutral[0] = 128.0f;
    neutral[1] = 128.0f;
    neutral[2] = 128.0f;
    neutral[3] = 128.0f;
    {
        /* DEBT(REG): retail builds I = 255.0f in a3. */
        register u32 unit __asm__("$7");

        /* DEBT(ORDER): keeps the lui after the vector stores. */
        __asm__ volatile("lui %0, 0x437f" : "=r"(unit));
        VU0_CTC2(21, unit);
    }
    VU0_LQC2(7, 0, depth);
    {
        /* DEBT(REG): retail builds the 4096,4096 guard band in a3. */
        register unsigned long guard __asm__("$7") = 0x4580000045800000UL;
        VU0_QMTC2(20, guard);
    }
    VU0_OP("vsub.xyzw $vf21,$vf0,$vf0");
    VU0_LQC2(13, 0, light);
    VU0_LQC2(14, 16, light);
    VU0_LQC2(15, 32, light);
    VU0_LQC2(16, 48, light);
    VU0_LQC2(5, 0, neutral);
    VU0_LQC2(6, 0, targetColor);
    num = which = 0;
    out = bank(0);
    base = out;
    out->q = 0;
    out->w[0] = 0x70000190;
    out++;
    {
    Entry *e;
    int k;
    for (k = 0, e = entries; k < mesh->count; k++, e++) {
        Submesh *sub = e->submesh;
        /* The 32-byte group header has kind/count at +1/+2, TEX0 at +8 and ALPHA bytes at +0x10. */
        Group *group = (Group *)((u8 *)sub + sub->group_offset);
        Vec *positions = (Vec *)((u8 *)sub + sub->vertex_offset);
        int remaining;
        normals = (Vec *)((u8 *)sub + sub->normal_offset);
        projected = (Vec *)Sg_PacketGetPtr();
        worldPoints = (Vec *)((u32)Sg_PacketGetPtr() + 0x60000U);
        fog = (float *)((u32)Sg_PacketGetPtr() + 0xc0000U);
        multiply_matrix(object, world, *e->matrix);
        multiply_matrix(transform, view, object);
        multiply_matrix(transform, projection, transform);
        VU0_LQC2(1, 0, transform);
        VU0_LQC2(2, 16, transform);
        VU0_LQC2(3, 32, transform);
        VU0_LQC2(4, 48, transform);
        PROJECT_POINTS(transform, positions, projected, sub->points, worldPoints, object, fog);
        multiply_matrix(transform, normal, *e->matrix);
        multiply_matrix(transform, lighting, transform);
        VU0_LQC2(9, 0, transform);
        VU0_LQC2(10, 16, transform);
        VU0_LQC2(11, 32, transform);
        for (remaining = sub->faces; remaining > 0;) {
            Triangle *face;
            ad(BASE + 2, ((unsigned long)group->tex0[1] << 32) | group->tex0[0], 6);
            ad(BASE + 3, ((unsigned long)group->alpha[1] << 32) | group->alpha[0], 66);
            face = (Triangle *)(group + 1);
            kick(ch, BASE);
            if (group->kind == 16)
                for (j = 0; j < group->count; j++, face++) {
                    unsigned flags;
                    /* Tier 1: load the three projected corners into vf22..vf24. */
                    __asm__ volatile("lqc2 $vf22, 0(%0)\n\tlqc2 $vf23, 0(%1)\n\tlqc2 $vf24, 0(%2)"
                                     :
                                     : "r"(face->vertex[0] * 16 + (u32)projected), "r"(face->vertex[1] * 16 + (u32)projected),
                                       "r"(face->vertex[2] * 16 + (u32)projected)
                                     : "memory");
                    VU0_OP("vsub.xyz $vf31,$vf23,$vf22");
                    VU0_OP("vsub.xyz $vf30,$vf24,$vf22");
                    VU0_OP("vopmula.xyz ACC,$vf31,$vf30");
                    VU0_OP("vopmsub.xyz $vf30,$vf30,$vf31");
                    VU0_SQC2(30, 0, cross);
                    if (cross[2] >= 0)
                        continue;
                    VU0_OP("vnop");
                    VU0_OP("ctc2 $0, $vi16");
                    CLIP(22);
                    CLIP(23);
                    CLIP(24);
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    /* DEBT(REG): retail reads the clip flags through a3 and masks them inside the block. */
                    __asm__ volatile("cfc2 $7, $vi16\n\tandi %0, $7, 0xc0" : "=r"(flags) : : "$7");
                    if (flags)
                        continue;
                    out++;
                    WRITE_VERTEX(22, 0);
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
                    if (++num >= 40) {
                        kick(ch, base);
                        which ^= 1;
                        num = 0;
                        out = bank(which);
                        base = out;
                        out->q = 0;
                        out->w[0] = 0x70000190;
                        out++;
                    }
                }
            if (num) {
                base->q = 0;
                base->w[0] = 0x70000000 | num * 10;
                num = 0;
                which ^= 1;
                kick(ch, base);
                out = bank(which);
                base = out;
                out->q = 0;
                out->w[0] = 0x70000190;
                out++;
            }
            remaining -= group->count;
            group = (Group *)face;
        }
    }
    }
    func_002DA610(0, 0);
}
