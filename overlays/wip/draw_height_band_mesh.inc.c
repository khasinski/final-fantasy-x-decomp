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
static inline void ad(Word *w, unsigned long val, unsigned long reg) {
    w->d[0] = val;
    w->d[1] = reg;
}
#define kick(ch, w)                                                                                                    \
    do {                                                                                                               \
        func_002DA610(0, 0);                                                                                           \
        func_002DBA28(ch, (u32)(w) | 0x80000000);                                                                      \
    } while (0)
#define CLIP(f)                                                                                                        \
    VU0_OP("vsub.xyw $vf30,$vf" #f ",$vf21");                                                                          \
    VU0_OP("vsub.xy $vf30,$vf20,$vf" #f)
static inline void blend_vertex_color(Vec output, float weight)
{
    union { float value; u32 bits; } factor;
    factor.value = weight;
    VU0_QMTC2(31, factor.bits);
    VU0_OP("vaddw.x $vf30,$vf0,$vf0w");
    VU0_OP("vsub.x $vf29,$vf30,$vf31");
    VU0_OP("vmulax.xyzw ACC,$vf6,$vf31x");
    VU0_OP("vmaddx.xyzw $vf28,$vf5,$vf29x");
    VU0_SQC2(28, 0, output);
}
/* A 28-byte triangle holds position indices at +0, UV pairs at +8, and normal indices at +0x14. */
#define WRITE_VERTEX(f, k)                                                                                                    \
    do {                                                                                                               \
        float y = worldPoints[face->vertex[k]][1];                                    \
        if (y < limit) {                                                               \
            vertical.values.heightOrDelta = limit - y;                                                   \
            if (vertical.values.heightOrDelta < vertical.values.band) {                                                        \
                float fraction = vertical.values.heightOrDelta * rate;                                         \
                blend_vertex_color(color, (1.0f - fraction) * 0.0f + fade * fraction);  \
            } else {                                                                   \
                blend_vertex_color(color, fade);                                       \
            }                                                                          \
        } else {                                                                       \
            blend_vertex_color(color, 0.0f);                                           \
        }                                                                              \
        st[0] = face->uv[k][0] * (1.0f / 4096.0f);                                                                     \
        st[1] = face->uv[k][1] * (1.0f / 4096.0f);                                                                     \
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
        {                                                                                                              \
            union {                                                                                                    \
                float value;                                                                                           \
                u32 i;                                                                                                 \
            } fogword;                                                                                                 \
            fogword.value = fog[face->vertex[k]];                                                                      \
            VU0_QMTC2(31, fogword.i);                                                                                  \
        }                                                                                                              \
        VU0_OP("vaddx.w $vf" #f ",$vf21,$vf31x");                                                                      \
        VU0_OP("vftoi4.xyzw $vf31,$vf" #f);                                                                            \
        VU0_SQC2(31, 0, out);                                                                                          \
        out++;                                                                                                         \
    } while (0)

void DRAW_HEIGHT_BAND_MESH(P1Chr *character, Mesh *mesh, Matrix world, Matrix normal, Matrix light, Vec targetColor, float progress, float fade) {
    Matrix projection, view, transform, object, lighting;
    Vec st, color, neutral;
    union {
        Vec position;
        struct { float heightOrDelta, originY, band; } values;
    } vertical;
    Vec depth;
    /* The height query returns Ch_GetFixHeight(character) * Ch_GetScaleY(character). */
    float limit, rate;
    int fogColor[4];
    Vec cross;
    int i, j, num, which;
    void *ch;
    Vec *projected, *worldPoints;
    float *fog;
    Word *out, *base;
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
    for (i = 0; i < 2; i++) {
        out = (Word *)((i & 1) == 0 ? 0x70000100 : 0x70002100);
        out++;
        for (j = 0; j < 40; j++) {
            out->q = 0;
            out->d[0] = 0x303dc00000008003UL;
            out->d[1] = 0x412;
            out += 10;
        }
    }
    PROJECT_MATRICES(projection, view);
    CHARACTER_POSITION(0, vertical.position, 2);
    vertical.values.heightOrDelta = CHARACTER_HEIGHT(0);
    vertical.values.band = vertical.values.heightOrDelta * 0.1f;
    limit = vertical.values.originY + ((1.0f - progress) * -4.0f + (vertical.values.heightOrDelta + 4.0f) * progress);
    rate = (1.f - fade) * 0.0f + (1.0f / vertical.values.band) * fade;
    LIGHT_MATRIX(lighting);
    st[2] = 1.0f;
    st[3] = 0;
    neutral[0] = neutral[1] = neutral[2] = neutral[3] = 128.0f;
    VU0_CTC2(21, 0x437f0000);
    VU0_LQC2(7, 0, depth);
    VU0_QMTC2(20, 0x4580000045800000UL);
    VU0_OP("vsub.xyzw $vf21,$vf0,$vf0");
    VU0_LQC2(13, 0, light);
    VU0_LQC2(14, 16, light);
    VU0_LQC2(15, 32, light);
    VU0_LQC2(16, 48, light);
    VU0_LQC2(5, 0, neutral);
    VU0_LQC2(6, 0, targetColor);
    num = which = 0;
    base = bank(0);
    base->q = 0;
    base->w[0] = 0x70000190;
    out = base + 1;
    for (i = 0; i < mesh->count; i++) {
        Entry *e = mesh->entries + i;
        Submesh *sub = e->submesh;
        /* The 32-byte group header has kind/count at +1/+2, TEX0 at +8 and ALPHA bytes at +0x10. */
        Group *group = (Group *)((u8 *)sub + sub->group_offset);
        Vec *positions = (Vec *)((u8 *)sub + sub->vertex_offset), *normals = (Vec *)((u8 *)sub + sub->normal_offset);
        int remaining;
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
            Triangle *face = (Triangle *)(group + 1);
            ad(BASE + 2, group->tex0[0] | ((unsigned long)group->tex0[1] << 32), 6);
            ad(BASE + 3, group->alpha[0] | ((unsigned long)group->alpha[1] << 32), 66);
            kick(ch, BASE);
            if (group->kind == 16)
                for (j = 0; j < group->count; j++, face++) {
                    unsigned flags;
                    VU0_LQC2(22, 0, projected[face->vertex[0]]);
                    VU0_LQC2(23, 0, projected[face->vertex[1]]);
                    VU0_LQC2(24, 0, projected[face->vertex[2]]);
                    VU0_OP("vsub.xyz $vf31,$vf23,$vf22");
                    VU0_OP("vsub.xyz $vf30,$vf24,$vf22");
                    VU0_OP("vopmula.xyz ACC,$vf31,$vf30");
                    VU0_OP("vopmsub.xyz $vf30,$vf30,$vf31");
                    VU0_SQC2(30, 0, cross);
                    if (cross[2] >= 0)
                        continue;
                    VU0_OP("vnop");
                    VU0_CTC2(16, 0);
                    CLIP(22);
                    CLIP(23);
                    CLIP(24);
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_CFC2(flags, 16);
                    if (flags & 0xc0)
                        continue;
                    out++;
                    WRITE_VERTEX(22, 0);
                    WRITE_VERTEX(23, 1);
                    WRITE_VERTEX(24, 2);
                    if (++num == 40) {
                        kick(ch, base);
                        which ^= 1;
                        base = bank(which);
                        base->q = 0;
                        base->w[0] = 0x70000190;
                        out = base + 1;
                        num = 0;
                    }
                }
            if (num) {
                base->q = 0;
                base->w[0] = 0x70000000 | num * 10;
                which ^= 1;
                kick(ch, base);
                base = bank(which);
                base->q = 0;
                base->w[0] = 0x70000190;
                out = base + 1;
                num = 0;
            }
            remaining -= group->count;
            group = (Group *)face;
        }
    }
    func_002DA610(0, 0);
}
