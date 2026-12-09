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

typedef struct {
    Vec position, transformed;
    float radius;
    u8 extra[28];
} Influence;
extern int func_002DA610(int, int);
extern int Sg_PacketGetPtr(void);
extern u32 *func_002DB6D8(int);
extern void func_002DBA28(void *, int);
extern void DEPTH_PARAMS(Vec, int *);
extern void PROJECT_MATRICES(Matrix, Matrix);
extern void LIGHT_MATRIX(Matrix);
extern void PROJECT_POINTS(Matrix, Vec *, Vec *, int, Vec *, Matrix, float *);
extern void COMPUTE_ALPHA(float *, Vec *, int, Influence *, int);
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
#ifdef PACKED_SIGNED_UV
#define TRIANGLES_PER_BANK 20
/* Build signed 12-bit fixed-point STQ and a zero fourth lane. */
static inline void load_uv(const u16 uv[2])
{
    int s = (s16)uv[0], t = (s16)uv[1];
    u_long128 sq, tq, packed;
    MMI_OP3("pextlw", sq, 4096, s);
    MMI_OP3Z("pextlw", tq, t);
    MMI_OP3("pextlw", packed, tq, sq);
    VU0_QMTC2(31, packed);
    VU0_OP("vitof12.xyzw $vf31,$vf31");
}
#define LOAD_FACE_UV(k) load_uv(face->uv[k])
#else
#define TRIANGLES_PER_BANK 40
#define LOAD_FACE_UV(k) \
        st[0] = face->uv[k][0] * (1.0f / 4096.0f);                                                                     \
        st[1] = face->uv[k][1] * (1.0f / 4096.0f);                                                                     \
        VU0_LQC2(31, 0, st);
#endif
#define WRITE_VERTEX(f, k)                                                                                                    \
    do {                                                                                                               \
        LOAD_FACE_UV(k); \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #f "w");                                                                    \
        VU0_SQC2(31, 0, out);                                                                                          \
        out++;                                                                                                         \
        color[3] = alpha[face->vertex[k]];                                                                             \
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

void DRAW_INFLUENCE_MESH(P1Chr *character, Mesh *mesh, Matrix world, Matrix normal, Matrix light, Influence *influences, int count) {
    Matrix projection, view, transform, object, lighting;
    Vec st, color, depth, cross;
    int fogColor[4];
    int i, j, num = 0, which = 0;
    void *ch;
    Vec *projected, *worldPoints;
    float *fog, *alpha;
    Word *out, *base;
    func_002DA610(0, 0);
    Ch_TextureLoadImage(character, -1);
    func_0010D4D8(character, -1);
    func_002DA610(0, 0);
    DEPTH_PARAMS(depth, fogColor);
#ifdef PACKED_SIGNED_UV
    func_002DA610(0, 0);
#endif
    ch = func_002DB6D8(2);
    BASE[0].q = 0;
    BASE[0].w[0] = 0x70000006;
    BASE[1].q = 0;
    ad(BASE + 1, 0x1000000000008005UL, 14);
    ad(BASE + 2, 0x7000d, 71);
    ad(BASE + 3, 33, 20);
    ad(BASE + 4, 0x31000108, 78);
    ad(BASE + 5, 5, 8);
    ad(BASE + 6, (long)fogColor[0] | ((unsigned long)(long)fogColor[1] << 8) | ((unsigned long)(long)fogColor[2] << 16),
       61);
    func_002DBA28(ch, 0xf0000000);
    func_002DA610(0, 0);
    BASE[0].q = 0;
    BASE[0].w[0] = 0x70000003;
    BASE[1].q = 0;
    ad(BASE + 1, 0x1000000000008002UL, 14);
    /* Each bank holds GIFtags with room for three ST/RGBAQ/XYZF vertices after each tag. */
    for (i = 0; i < 2; i++)
        for (j = 0; j < TRIANGLES_PER_BANK; j++) {
            Word *tag = bank(i) + 1 + 10 * j;
            tag->q = 0;
            ad(tag, 0x303dc00000008003UL, 0x412);
        }
    PROJECT_MATRICES(projection, view);
    LIGHT_MATRIX(lighting);
    st[2] = 1.0f;
    st[3] = 0;
    color[0] = color[1] = color[2] = color[3] = 128.0f;
    VU0_CTC2(21, 0x437f0000);
    VU0_LQC2(25, 0, depth);
    VU0_QMTC2(20, 0x4580000045800000UL);
    VU0_OP("vsub.xyzw $vf21,$vf0,$vf0");
    VU0_LQC2(13, 0, light);
    VU0_LQC2(14, 16, light);
    VU0_LQC2(15, 32, light);
    VU0_LQC2(16, 48, light);
    base = bank(0);
    base->q = 0;
    base->w[0] = (0x70000000 | TRIANGLES_PER_BANK * 10);
    out = base + 1;
    /* The projection and influence helpers share these four regions of the packet arena. */
    projected = (Vec *)Sg_PacketGetPtr();
    worldPoints = (Vec *)(Sg_PacketGetPtr() + 0x60000);
    fog = (float *)(Sg_PacketGetPtr() + 0xc0000);
    alpha = (float *)(Sg_PacketGetPtr() + 0xf0000);
    for (i = 0; i < mesh->count; i++) {
        Entry *e = mesh->entries + i;
        Submesh *sub = e->submesh;
        Group *group = (Group *)((u8 *)sub + sub->group_offset);
        Vec *positions = (Vec *)((u8 *)sub + sub->vertex_offset), *normals = (Vec *)((u8 *)sub + sub->normal_offset);
        int remaining;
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
        for (j = 0; j < count; j++) {
            VU0_LQC2(31, 0, influences[j].position);
            VU0_LQC2(30, 0, object);
            VU0_LQC2(29, 16, object);
            VU0_LQC2(28, 32, object);
            VU0_LQC2(27, 48, object);
            VU0_OP("vmulax.xyzw ACC,$vf30,$vf31x");
            VU0_OP("vmadday.xyzw ACC,$vf29,$vf31y");
            VU0_OP("vmaddaz.xyzw ACC,$vf28,$vf31z");
            VU0_OP("vmaddw.xyzw $vf26,$vf27,$vf31w");
            VU0_SQC2(26, 0, influences[j].transformed);
        }
        COMPUTE_ALPHA(alpha, worldPoints, sub->points, influences, count);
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
                    if (++num == TRIANGLES_PER_BANK) {
                        kick(ch, base);
                        which ^= 1;
                        base = bank(which);
                        base->q = 0;
                        base->w[0] = (0x70000000 | TRIANGLES_PER_BANK * 10);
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
                base->w[0] = (0x70000000 | TRIANGLES_PER_BANK * 10);
                out = base + 1;
                num = 0;
            }
            remaining -= group->count;
            group = (Group *)face;
        }
    }
    func_002DA610(0, 0);
}
