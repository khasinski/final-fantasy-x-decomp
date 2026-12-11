/* 09478:5138. The caller supplies one entry for each visible model part. */
#include "common.h"
#include "../../textured_mesh_matrix.h"
#include "vu0.h"
typedef float Vec[4] __attribute__((aligned(16)));
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} Word;
#include "../../p1_overlay.h"
#include "textured_mesh_geometry.h"

extern int func_002DA610(int, int);
extern int Sg_PacketGetPtr(void);
extern u32 *func_002DB6D8(int);
extern void func_002DBA28(void *, int);
extern void func_01B0A440(Matrix, Matrix);
extern void func_01B0A5F0(Matrix);
extern void func_01B050F8(Vec *, Vec *, int);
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
#define WRITE_VERTEX(f, k)                                                                                             \
    do {                                                                                                               \
        st[0] = face->uv[k][0] * (1.0f / 4096.0f);                                                                     \
        st[1] = face->uv[k][1] * (1.0f / 4096.0f);                                                                     \
        VU0_LQC2(31, 0, st);                                                                                           \
        VU0_OP("vmulw.xyz $vf31,$vf31,$vf" #f "w");                                                                    \
        VU0_SQC2(31, 0, out);                                                                                          \
        out++;                                                                                                         \
        VU0_LQC2(18, 0, normals[face->normal[k]]);                                                                     \
        VU0_OP("vmulax.xyzw ACC,$vf9,$vf18x");                                                                         \
        VU0_OP("vmadday.xyzw ACC,$vf10,$vf18y");                                                                       \
        VU0_OP("vmaddz.xyzw $vf30,$vf11,$vf18z");                                                                      \
        VU0_OP("vmaxx.xyz $vf30,$vf30,$vf0x");                                                                         \
        VU0_OP("vmulax.xyzw ACC,$vf13,$vf30x");                                                                        \
        VU0_OP("vmadday.xyzw ACC,$vf14,$vf30y");                                                                       \
        VU0_OP("vmaddaz.xyzw ACC,$vf15,$vf30z");                                                                       \
        VU0_OP("vmaddw.xyzw $vf30,$vf16,$vf0w");                                                                       \
        VU0_OP("vmul.xyzw $vf30,$vf30,$vf19");                                                                         \
        VU0_OP("vmaxx.xyz $vf30,$vf30,$vf0x");                                                                         \
        VU0_OP("vminii.xyz $vf30,$vf30,I");                                                                            \
        VU0_OP("vftoi0.xyzw $vf30,$vf30");                                                                             \
        VU0_SQC2(30, 0, out);                                                                                          \
        out->w[3] = opacity;                                                                                           \
        out++;                                                                                                         \
        VU0_OP("vftoi4.xy $vf31,$vf" #f);                                                                              \
        VU0_OP("vftoi0.zw $vf31,$vf" #f);                                                                              \
        VU0_SQC2(31, 0, out);                                                                                          \
        out++;                                                                                                         \
    } while (0)

void func_01B05138(P1Chr *character, Entry *entry, Matrix world, Matrix normal, Matrix light, int alpha) {
    Matrix projection, view, transform, lighting;
    Vec st, color, cross, *projected;
    int i, j, num = 0, which = 0, opacity;
    void *ch;
    Word *out, *base;
    Ch_TextureSetImageBase(character, -1, 15360);
    Ch_TextureSetClutBase(character, -1, 12000);
    Ch_TextureLoadImage(character, -1);
    func_0010D4D8(character, -1);
    BASE[0].q = 0;
    BASE[0].w[0] = 0x70000003;
    BASE[1].q = 0;
    ad(BASE + 1, 0x1000000000008002UL, 14);
    /* Each bank holds 20 GIFtags with room for three ST/RGBAQ/XYZF vertices after each tag. */
    for (i = 0; i < 2; i++) {
        bank(i)->q = 0;
        bank(i)->w[0] = 0x700000c8;
        for (j = 0; j < 20; j++) {
            Word *tag = bank(i) + 1 + 10 * j;
            tag->q = 0;
            ad(tag, 0x300dc00000008003UL, 0x512);
        }
    }
    ch = func_002DB6D8(2);
    func_01B0A440(projection, view);
    func_01B0A5F0(lighting);
    /* Retail shifts in a 32-bit register before the signed division. */
    opacity = (s32)((u32)alpha << 7) / 128;
    st[2] = 1.0f;
    st[3] = 0;
    VU0_CTC2(21, 0x437f0000);
    VU0_QMTC2(20, 0x4580000045800000UL);
    VU0_OP("vsub.xyzw $vf21,$vf0,$vf0");
    VU0_LQC2(13, 0, light);
    VU0_LQC2(14, 16, light);
    VU0_LQC2(15, 32, light);
    VU0_LQC2(16, 48, light);
    color[0] = color[1] = color[2] = color[3] = 128.0f;
    VU0_LQC2(19, 0, color);
    base = bank(0);
    out = base + 1;
    {
        Entry *e = entry;
        Submesh *sub = e->submesh;
        Group *group = (Group *)((u8 *)sub + sub->group_offset);
        Vec *positions = (Vec *)((u8 *)sub + sub->vertex_offset), *normals = (Vec *)((u8 *)sub + sub->normal_offset);
        int remaining;
        multiply_matrix(transform, world, *e->matrix);
        multiply_matrix(transform, view, transform);
        multiply_matrix(transform, projection, transform);
        VU0_LQC2(1, 0, transform);
        VU0_LQC2(2, 16, transform);
        VU0_LQC2(3, 32, transform);
        VU0_LQC2(4, 48, transform);
        projected = (Vec *)Sg_PacketGetPtr();
        func_01B050F8(positions, projected, sub->points);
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
                    if (cross[2] > 0)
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
                    if (++num == 20) {
                        kick(ch, base);
                        which ^= 1;
                        base = bank(which);
                        base->q = 0;
                        base->w[0] = 0x700000c8;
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
                base->w[0] = 0x700000c8;
                out = base + 1;
                num = 0;
            }
            remaining -= group->count;
            group = (Group *)face;
        }
    }
    func_002DA610(0, 0);
}
