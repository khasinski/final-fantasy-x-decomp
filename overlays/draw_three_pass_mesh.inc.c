#include "ffx/dma_channel.h"
/* Three-pass mesh renderer: every triangle becomes one 36-qword scratchpad packet with three 12-qword GIF passes.
 * Pass 1 maps the caller's UV stream, pass 2 the mesh UVs with the face colors and pass 3 an environment
 * reflection from the rotated normals. All three share the projected XYZ.
 * The including file defines DRAW_THREE_PASS_MESH, GET_VIEW, EFFECT, TEXTURES and MESH_EFFECT_TYPE. */
#include "vu0.h"
#include "three_pass_mesh_state.h"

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
/* Fixed-point XYZ triple; a struct (not s16[3]) so its loads are scheduled ahead of the vector stores. */
typedef struct {
    s16 x, y, z;
} ShortVec;

extern void func_002DA610(int, int);
extern void sceVu0UnitMatrix(Matrix);
extern void sceVu0RotMatrix(Matrix, Matrix, float *);
extern void *GET_VIEW(int);
extern void sceVu0CopyMatrix(Matrix, void *);
extern void sceVu0MulMatrix(Matrix, Matrix, Matrix);
extern int sceVu0ClipScreen3(Vec, Vec, Vec);
struct Oef2Hdr;
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern MESH_EFFECT_TYPE *EFFECT;
extern struct Oef2Hdr TEXTURES;
extern unsigned long g_GsEnvInitPacket[];

/* out = m * in, optionally divided by its w. */
static inline void transform(Vec out, Matrix m, Vec in, int project)
{
    if (project) {
        __asm__ volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0x0(%1)\n\tlqc2 $vf2, 0x10(%1)\n\tlqc2 $vf3, 0x20(%1)\n\tlqc2 $vf4, 0x30(%1)\n\t"
                         "vmulax.xyzw ACC,$vf1,$vf5x\n\tvmadday.xyzw ACC,$vf2,$vf5y\n\tvmaddaz.xyzw ACC,$vf3,$vf5z\n\tvmaddw.xyzw $vf6,$vf4,$vf5w\n\t"
                         "vdiv Q,$vf0w,$vf6w\n\tvwaitq\n\tvmulq.xyz $vf6,$vf6,Q\n\tsqc2 $vf6, 0(%0)"
                         : : "r"(out), "r"(m), "r"(in) : "memory");
    } else {
        __asm__ volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0x0(%1)\n\tlqc2 $vf2, 0x10(%1)\n\tlqc2 $vf3, 0x20(%1)\n\tlqc2 $vf4, 0x30(%1)\n\t"
                         "vmulax.xyzw ACC,$vf1,$vf5x\n\tvmadday.xyzw ACC,$vf2,$vf5y\n\tvmaddaz.xyzw ACC,$vf3,$vf5z\n\tvmaddw.xyzw $vf6,$vf4,$vf5w\n\t"
                         "sqc2 $vf6, 0(%0)"
                         : : "r"(out), "r"(m), "r"(in) : "memory");
    }
}

/* STQ: the texture coordinates divided by the clip w; returns the next quadword. */
static inline Qword *stq(Qword *out, Vec st, float w)
{
    __asm__ volatile("lqc2 $vf1, 0(%1)\n\tqmtc2 %2, $vf2\n\tvdiv Q,$vf0w,$vf2x\n\tvwaitq\n\tvmulq.xyz $vf1,$vf1,Q\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(out), "r"(st), "r"(w) : "memory");
    return out + 1;
}

static inline void copy_qword(void *dst, void *src)
{
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc preserves the 560-byte stack frame and s1..s7 save offsets (merging shrinks frame to 544B). */
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

/* One corner: STQ of each pass, the face color (pass 2) shared by the other two passes with their own alpha,
 * then the shared XYZF2. A plain block (not do/while) so CSE shares the reflection alpha across corners.
 * DEBT(TYPE): the narrowing casts give each divide-by-zero trap its own copy of 128, as in retail;
 * the first corner's colour divide shares the plain register. 128 is set after the STQ asm so it is
 * loaded where retail loads it. */
#define VERTEX(k)                                                                                  \
    {                                                                                              \
        position[0] = positions[face->pos[k]].x;                                                   \
        position[1] = positions[face->pos[k]].y;                                                   \
        position[2] = positions[face->pos[k]].z;                                                   \
        transform(projected[k], matrix, position, 1);                                              \
        st[0] = face->uv[k][0] * (1.f / 4096.f);                                                   \
        st[1] = face->uv[k][1] * (1.f / 4096.f);                                                   \
        p = stq(p, st, projected[k][3]);                                                           \
        /* XYZ are signed 12-bit fixed-point normals. */                                           \
        normal[0] = normals[face->normal[k]].x * (1.f / 4096.f);                                   \
        normal[1] = normals[face->normal[k]].y * (1.f / 4096.f);                                   \
        normal[2] = normals[face->normal[k]].z * (1.f / 4096.f);                                   \
        transform(st, axis, normal, 0);                                                            \
        st[0] = (*externalUV)[0];                                                                  \
        st[1] = (*externalUV)[1];                                                                  \
        externalUV++;                                                                              \
        st[2] = 1;                                                                                 \
        stq(map, st, projected[k][3]);                                                             \
        map++;                                                                                     \
        transform(st, env, normal, 0);                                                             \
        st[0] = (st[0] + 1.f) * .5f;                                                               \
        st[1] = (st[1] + 1.f) * .5f;                                                               \
        st[2] = 1;                                                                                 \
        stq(reflection, st, projected[k][3]);                                                      \
        reflection++;                                                                              \
        if (k == 0) full = 128;                                                                    \
        p->w[0] = face->color[k][0];                                                               \
        p->w[1] = face->color[k][1];                                                               \
        p->w[2] = face->color[k][2];                                                               \
        p->w[3] = (int)(face->color[k][3] * alpha) / (k ? (int)(short)full : full);                \
        copy_qword(map, p);                                                                        \
        map->w[3] = full;                                                                          \
        copy_qword(reflection, p);                                                                 \
        reflection->w[3] = (int)(reflectionAlpha << 7) / (int)(short)full;                         \
        map++;                                                                                     \
        p++;                                                                                       \
        reflection++;                                                                              \
        VU0_LQC2(1, 0, projected[k]);                                                              \
        VU0_OP("vftoi4.xy $vf2,$vf1");                                                             \
        VU0_OP("vftoi0.zw $vf2,$vf1");                                                             \
        VU0_SQC2(2, 0, p);                                                                         \
        copy_qword(map, p);                                                                        \
        copy_qword(reflection, p);                                                                 \
        p++;                                                                                       \
        map++;                                                                                     \
        reflection++;                                                                              \
    }

void DRAW_THREE_PASS_MESH(Mesh *mesh, Matrix matrix, Vec *externalUV, int alpha, int blend, int reflectionAlpha)
{
    Matrix axis, env, view;
    Vec projected[3], spare, position, normal, st;
    Qword *p = (Qword *)0x70000000;
    Qword *map, *reflection;
    void *camera;
    DmaChannel *ch;
    Group *g;
    Qword *base;
    Face *face;
    ShortVec *positions, *normals;
    MESH_EFFECT_TYPE *fx;
    unsigned long tex;
    int full;
    int left, j;
    u32 flags;
    unsigned long wide;

    func_002DA610(0, 0);
    ch = sceDmaGetChan(2);
    flags = mesh->flags;
    p->q = 0;
    p->w[0] = 0x70000005;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008004UL;
    p->d[1] = 14;
    p++;
    p->d[0] = 0x3000d;
    p->d[1] = 71;
    p++;
    p->d[0] = 0x31000108;
    p->d[1] = 78;
    p++;
    p->d[0] = flags & 4 ? 0 : 5;
    p->d[1] = 8;
    p++;
    p->d[0] = 0x8000008080UL;
    p->d[1] = 59;
    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);
    g = (Group *)((u8 *)mesh + mesh->groups);
    positions = (ShortVec *)((u8 *)mesh + mesh->positions);
    normals = (ShortVec *)((u8 *)mesh + mesh->normals);
    /* Retail assigns the normal XYZ lanes only. Its rotation matrices have zero translation. */
    fx = EFFECT;
    st[2] = 1;
    position[3] = 1;
    st[3] = 0;
    sceVu0UnitMatrix(axis);
    sceVu0RotMatrix(axis, axis, fx->mesh.rotation.vectors.axis);
    camera = GET_VIEW(0);
    sceVu0UnitMatrix(env);
    sceVu0RotMatrix(env, env, fx->mesh.rotation.vectors.reflection);
    sceVu0CopyMatrix(view, camera);
    view[3][0] = 0;
    view[3][1] = 0;
    view[3][2] = 0;
    sceVu0MulMatrix(env, env, view);
    for (left = mesh->faceCount; left > 0; left -= g->count, g = (Group *)face) {
        face = (Face *)(g + 1);
        tex = ((unsigned long)g->tex0[1] << 32) | g->tex0[0];
        /* Bank parity restarts per group and counts culled triangles as well. */
        if (g->kind == 3) {
            for (j = 0; j < g->count; j++, face++) {
                /* Widened per triangle: GCSE then keeps the 64-bit blend unshifted across the loop. */
                wide = blend;
                if ((j & 1) == 0)
                    p = (Qword *)0x70000000;
                else
                    p = (Qword *)0x70002000;
                base = p;
                p->q = 0;
                p->w[0] = 0x70000024;
                p++;
                map = p;
                p += 12;
                p->q = 0;
                p->d[0] = 0xb02dc00000008001UL;
                p->d[1] = 0x05125125126eUL;
                reflection = p + 12;
                p++;
                p->d[0] = 0x8000000048UL;
                p->d[1] = 66;
                p++;
                p->d[0] = tex;
                p++;
                map->q = 0;
                map->d[0] = 0xb02dc00000008001UL;
                map->d[1] = 0x05125125126eUL;
                map++;
                map->d[0] = (wide << 32) | 100;
                map->d[1] = 66;
                map++;
                map->d[0] = 0x664a21a00UL;
                map++;
                reflection->q = 0;
                reflection->d[0] = 0xb02dc00000008001UL;
                reflection->d[1] = 0x05125125126eUL;
                reflection++;
                reflection->d[0] = 0x8000000048UL;
                reflection->d[1] = 66;
                reflection++;
                reflection->d[0] = *(unsigned long *)op_oef2_a_get(&TEXTURES, 2, 14);
                reflection++;
                VERTEX(0)
                VERTEX(1)
                VERTEX(2)
                {
                    /* DEBT(FAKE): a dead cycle that flow deletes before register allocation. Its six
                       insns grow GCSE's expression hash table to retail's size, which orders the PRE
                       reaching registers (and so the spill slots) as retail does. */
                    int d1, d2, d3, d4, d5, d6;
                    d1 = d2 ^ j;
                    d2 = d1 + left;
                    d3 = d4 ^ j;
                    d4 = d3 + left;
                    d5 = d6 ^ j;
                    d6 = d5 + left;
                }
                if (!sceVu0ClipScreen3(projected[0], projected[1], projected[2])) {
                    func_002DA610(0, 0);
                    sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(base));
                }
            }
        }
    }
    func_002DA610(0, 0);
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002UL;
    p->d[1] = 14;
    p++;
    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = 71;
    p++;
    p->d[0] = g_GsEnvInitPacket[6];
    p->d[1] = 78;
    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);
}
