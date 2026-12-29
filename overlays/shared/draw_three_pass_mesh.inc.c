/* Three-pass mesh renderer: every triangle becomes one 36-qword scratchpad packet with three 12-qword GIF passes.
 * Pass 1 maps the caller's UV stream, pass 2 the mesh UVs with the face colors and pass 3 an environment
 * reflection from the rotated normals. All three share the projected XYZ.
 * The including file defines DRAW_THREE_PASS_MESH, GET_VIEW, EFFECT, TEXTURES and MESH_EFFECT_TYPE. */
#include "vu0.h"
#include "three_pass_mesh_state.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/color/color_modulate.h"
#include "ffx/oef2.h"
#include "ffx/gs_prim.h"
#include "shared/draw/packet/gs_packet.h"

typedef float Vec[4] __attribute__((aligned(16)));
typedef Vec Matrix[4];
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

extern void *GET_VIEW(int);
extern int sceVu0ClipScreen3(Vec, Vec, Vec);
extern MESH_EFFECT_TYPE *EFFECT;
extern struct Oef2Hdr TEXTURES;
extern u64 g_GsEnvInitPacket[];

/* One pass: the GIF tag, ALPHA_1, TEX0_1, then the three corners. */
#define PASS_QWC 12
#define PASS_TAG SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE, 1, 1, 0, 1, 0, 0, 0, 0), 0, 11)
#define PASS_REGS (GIF_REGS2(GIF_REG_AD, GIF_REG_TEX0_1) | (GIF_REGS_TRIANGLE(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZ2) << 8))
#define ADD_TEXTURE SCE_GS_SET_ALPHA(0, 2, 0, 1, 128) /* the texture added to the picture */
/* The copy of the picture, as warp_grid.inc.c makes it. */
#define PICTURE_TEXTURE SCE_GS_SET_TEX0(0x1A00, 8, SCE_GS_PSMCT16S, 9, 9, 1, 0, 0, 0, 0, 0, 0)

/* out = m * in, optionally divided by its w. */
static inline void transform(Vec out, Matrix m, Vec in, int project)
{
    if (project) {
        OVL_PROJECT_POINT(out, m, in);
    } else {
        OVL_APPLY_MATRIX(out, m, in);
    }
}

/* STQ: the texture coordinates divided by the clip w; returns the next quadword. */
static inline Qword *stq(Qword *out, Vec st, float w)
{
    OVL_DIV_XYZ(out, st, w);
    return out + 1;
}

static inline void copy_qword(void *dst, void *src)
{
    /* DEBT(ORDER): lq and sq are two asm statements. Together with the dead cycle below they grow GCSE's expression hash
       table to retail's size; as the one block of MMI_COPY_VEC_A3 only the order of the spill slots differs. */
    MMI_COPY_LQ_A3(src);
    MMI_COPY_SQ_A3(dst);
}

/* One corner: STQ of each pass, the face color (pass 2) shared by the other two passes with their own alpha,
 * then the shared XYZ2. A plain block (not do/while) so CSE shares the reflection alpha across corners. */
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
        p->w[0] = face->color[k][0];                                                               \
        p->w[1] = face->color[k][1];                                                               \
        p->w[2] = face->color[k][2];                                                               \
        p->w[3] = modulate(face->color[k][3], alpha, 128);                                         \
        copy_qword(map, p);                                                                        \
        map->w[3] = 128;                                                                           \
        copy_qword(reflection, p);                                                                 \
        reflection->w[3] = modulate(128, reflectionAlpha, 128);                                    \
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
    Qword *p = GS_PACKET;
    Qword *map, *reflection;
    void *camera;
    DmaChannel *ch;
    Group *g;
    Qword *base;
    Face *face;
    ShortVec *positions, *normals;
    MESH_EFFECT_TYPE *fx;
    unsigned long tex;
    int left, j;
    u32 flags;
    unsigned long wide;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);
    flags = mesh->flags;
    GS_PACKET_BEGIN(p, 4);
    GS_PACKET_ADD(p, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GS_PACKET_ADD(p, SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0), GS_REG_ZBUF_1);
    GS_PACKET_ADD(p, flags & 4 ? 0 : SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GS_PACKET_ADD(p, SCE_GS_SET_TEXA(128, 1, 128), GS_REG_TEXA);
    GS_PACKET_SEND(ch);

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
                p = SCRATCHPAD_BANK(j & 1);
                base = p;
                p->q = 0;
                p->w[0] = DMA_TAG_END(3 * PASS_QWC);
                p++;
                map = p;
                p += PASS_QWC;
                p->q = 0;
                p->d[0] = PASS_TAG;
                p->d[1] = PASS_REGS;
                reflection = p + PASS_QWC;
                p++;
                p->d[0] = ADD_TEXTURE;
                p->d[1] = GS_REG_ALPHA_1;
                p++;
                p->d[0] = tex;
                p++;
                map->q = 0;
                map->d[0] = PASS_TAG;
                map->d[1] = PASS_REGS;
                map++;
                map->d[0] = SCE_GS_SET_ALPHA(0, 1, 2, 1, wide);
                map->d[1] = GS_REG_ALPHA_1;
                map++;
                map->d[0] = PICTURE_TEXTURE;
                map++;
                reflection->q = 0;
                reflection->d[0] = PASS_TAG;
                reflection->d[1] = PASS_REGS;
                reflection++;
                reflection->d[0] = ADD_TEXTURE;
                reflection->d[1] = GS_REG_ALPHA_1;
                reflection++;
                reflection->d[0] = *(unsigned long *)op_oef2_a_get(&TEXTURES, OEF2_TABLE_TEXTURES, 14);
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
                    sceGsSyncPath(0, 0);
                    sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(base));
                }
            }
        }
    }
    sceGsSyncPath(0, 0);
    GS_PACKET_BEGIN(p, 2);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[GS_ENV_TEST], GS_REG_TEST_1);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[GS_ENV_ZBUF], GS_REG_ZBUF_1);
    GS_PACKET_SEND(ch);
}
