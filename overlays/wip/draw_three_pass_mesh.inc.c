#include "vu0.h"
#include "../three_pass_mesh_state.h"
typedef float Vec[4] __attribute__((aligned(16)));
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} Qword;
typedef struct {
    u32 flags, groups, positions, normals;
    s16 faceCount;
} Mesh;
typedef struct {
    u8 flag;
    s8 kind;
    s16 count;
    u32 unused, tex0[2];
} Group;
typedef struct {
    u8 color[3][4];
    u16 pos[3], pad;
    u16 uv[3][2];
    u16 normal[3], unused;
} Face;
typedef s16 ShortVec[3];
extern void func_002DA610(int, int);
extern void *func_002DB6D8(int);
extern void func_002DBA28(void *, int);
extern void func_002DD128(Matrix);
extern void func_002DD3C0(Matrix, Matrix, float *);
extern void *GET_VIEW(int);
extern void func_002DD0C0(Matrix, void *);
extern void func_002DCE38(Matrix, Matrix, Matrix);
extern int func_002DD9F8(Vec, Vec, Vec);
extern unsigned long *op_oef2_a_get(void *, int, int);
extern MESH_EFFECT_TYPE *EFFECT;
extern u8 TEXTURES[];
extern unsigned long D_006F2CE0[];
static inline void ad(Qword *q, unsigned long value, unsigned long reg) {
    q->d[0] = value;
    q->d[1] = reg;
}
static inline void transform(Vec out, Matrix m, Vec in, int project) {
    VU0_LQC2(5, 0, in);
    VU0_LQC2(1, 0, m);
    VU0_LQC2(2, 16, m);
    VU0_LQC2(3, 32, m);
    VU0_LQC2(4, 48, m);
    VU0_OP("vmulax.xyzw ACC,$vf1,$vf5x");
    VU0_OP("vmadday.xyzw ACC,$vf2,$vf5y");
    VU0_OP("vmaddaz.xyzw ACC,$vf3,$vf5z");
    VU0_OP("vmaddw.xyzw $vf6,$vf4,$vf5w");
    if (project) {
        VU0_OP("vdiv Q,$vf0w,$vf6w");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyz $vf6,$vf6,Q");
    }
    VU0_SQC2(6, 0, out);
}
static inline void stq(Qword *out, Vec st, float w) {
    union {
        float f;
        u32 bits;
    } clipW;
    clipW.f = w;
    VU0_LQC2(1, 0, st);
    VU0_QMTC2(2, clipW.bits);
    VU0_OP("vdiv Q,$vf0w,$vf2x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf1,$vf1,Q");
    VU0_SQC2(1, 0, out);
}
/* Each 36-qword packet has three 12-qword GIF passes. Pass 1 uses the caller UV stream,
 * pass 2 uses mesh UVs, and pass 3 uses the rotated normal. All share projected XYZ. */
#define VERTEX(k)                                                                                            \
    do {                                                                                                     \
        ShortVec *v = &positions[face->pos[k]], *n = &normals[face->normal[k]];                              \
        Qword *map = base + 4 + 3 * k, *material = map + 12, *reflection = map + 24;                         \
        position[0] = (*v)[0];                                                                               \
        position[1] = (*v)[1];                                                                               \
        position[2] = (*v)[2];                                                                               \
        transform(projected[k], matrix, position, 1);                                                        \
        st[0] = face->uv[k][0] * (1.f / 4096.f);                                                             \
        st[1] = face->uv[k][1] * (1.f / 4096.f);                                                             \
        stq(material, st, projected[k][3]);                                                                  \
        /* XYZ are signed 12-bit fixed-point normals. */                                                     \
        normal[0] = (*n)[0] * (1.f / 4096.f);                                                                \
        normal[1] = (*n)[1] * (1.f / 4096.f);                                                                \
        normal[2] = (*n)[2] * (1.f / 4096.f);                                                                \
        transform(st, axis, normal, 0);                                                                      \
        st[0] = (*externalUV)[0];                                                                            \
        st[1] = (*externalUV)[1];                                                                            \
        st[2] = 1;                                                                                           \
        externalUV++;                                                                                        \
        stq(map, st, projected[k][3]);                                                                       \
        transform(st, env, normal, 0);                                                                       \
        st[0] = (st[0] + 1.f) * .5f;                                                                         \
        st[1] = (st[1] + 1.f) * .5f;                                                                         \
        st[2] = 1;                                                                                           \
        stq(reflection, st, projected[k][3]);                                                                \
        material[1].w[0] = face->color[k][0];                                                                \
        material[1].w[1] = face->color[k][1];                                                                \
        material[1].w[2] = face->color[k][2];                                                                \
        material[1].w[3] = (int)((unsigned)face->color[k][3] * alpha) / 128;                                 \
        map[1].q = material[1].q;                                                                            \
        map[1].w[3] = 128;                                                                                   \
        reflection[1].q = material[1].q;                                                                     \
        reflection[1].w[3] = (int)((unsigned)reflectionAlpha << 7) / 128;                                    \
        VU0_LQC2(1, 0, projected[k]);                                                                        \
        VU0_OP("vftoi4.xy $vf2,$vf1");                                                                       \
        VU0_OP("vftoi0.zw $vf2,$vf1");                                                                       \
        VU0_SQC2(2, 32, material);                                                                           \
        map[2].q = material[2].q;                                                                            \
        reflection[2].q = material[2].q;                                                                     \
    } while (0)
void DRAW_THREE_PASS_MESH(Mesh *mesh, Matrix matrix, Vec *externalUV, int alpha, int blend,
                          int reflectionAlpha) {
    Matrix axis, env, view;
    Vec projected[3], position, normal, st;
    Qword *setup = (Qword *)0x70000000, *base;
    Group *g;
    ShortVec *positions, *normals;
    MESH_EFFECT_TYPE *fx;
    void *camera, *ch;
    int left, j;
    func_002DA610(0, 0);
    ch = func_002DB6D8(2);
    setup->q = 0;
    setup->w[0] = 0x70000005;
    setup[1].q = 0;
    ad(setup + 1, 0x1000000000008004UL, 14);
    ad(setup + 2, 0x3000d, 71);
    ad(setup + 3, 0x31000108, 78);
    ad(setup + 4, mesh->flags & 4 ? 0 : 5, 8);
    ad(setup + 5, 0x8000008080UL, 59);
    func_002DBA28(ch, 0xf0000000);
    func_002DA610(0, 0);
    g = (Group *)((u8 *)mesh + mesh->groups);
    positions = (ShortVec *)((u8 *)mesh + mesh->positions);
    normals = (ShortVec *)((u8 *)mesh + mesh->normals);
    /* Retail assigns the normal XYZ lanes only. Its rotation matrices have zero translation. */
    fx = EFFECT;
    position[3] = 1;
    st[2] = 1;
    st[3] = 0;
    func_002DD128(axis);
    func_002DD3C0(axis, axis, fx->mesh.axisRotation);
    camera = GET_VIEW(0);
    func_002DD128(env);
    func_002DD3C0(env, env, fx->mesh.reflectionRotation);
    func_002DD0C0(view, camera);
    view[3][0] = view[3][1] = view[3][2] = 0;
    func_002DCE38(env, env, view);
    for (left = mesh->faceCount; left > 0;) {
        Face *face = (Face *)(g + 1);
        unsigned long tex = g->tex0[0] | ((unsigned long)g->tex0[1] << 32);
        /* Bank parity restarts per group and counts culled triangles as well. */
        if (g->kind == 3)
            for (j = 0; j < g->count; j++, face++) {
                base = (Qword *)(j & 1 ? 0x70002000 : 0x70000000);
                base->q = 0;
                base->w[0] = 0x70000024;
                ad(base + 13, 0xb02dc00000008001UL, 0x05125125126eUL);
                ad(base + 14, 0x8000000048UL, 66);
                base[15].d[0] = tex;
                ad(base + 1, 0xb02dc00000008001UL, 0x05125125126eUL);
                ad(base + 2, ((unsigned long)blend << 32) | 100, 66);
                base[3].d[0] = 0x664a21a00UL;
                ad(base + 25, 0xb02dc00000008001UL, 0x05125125126eUL);
                ad(base + 26, 0x8000000048UL, 66);
                base[27].d[0] = *op_oef2_a_get(TEXTURES, 2, 14);
                VERTEX(0);
                VERTEX(1);
                VERTEX(2);
                if (!func_002DD9F8(projected[0], projected[1], projected[2])) {
                    func_002DA610(0, 0);
                    func_002DBA28(ch, (u32)base | 0x80000000);
                }
            }
        left -= g->count;
        g = (Group *)face;
    }
    func_002DA610(0, 0);
    setup->q = 0;
    setup->w[0] = 0x70000003;
    setup[1].q = 0;
    ad(setup + 1, 0x1000000000008002UL, 14);
    ad(setup + 2, D_006F2CE0[12], 71);
    ad(setup + 3, D_006F2CE0[6], 78);
    func_002DBA28(ch, 0xf0000000);
    func_002DA610(0, 0);
}
