#include "ffx/model_work.h"
#include "common.h"
#include "ffx/dma_channel.h"
#include "textured_mesh_matrix.h"
#include "vu0.h"
#include "vu0_overlay.h"
typedef float Vec[4] __attribute__((aligned(16)));
typedef Vec Matrix[4];
typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} Word;
#include "textured_mesh_geometry.h"
#include "p1_overlay.h"

extern int sceGsSyncPath(int, int);
extern void DEPTH_PARAMS(Vec, int *);
extern void PROJECT_MATRICES(Matrix, Matrix);
extern void LIGHT_MATRIX(Matrix);
extern void PROJECT_POINTS(Matrix, Vec *, Vec *, int, Vec *, Matrix, float *);
extern void CHARACTER_POSITION(int, Vec, int);
extern float CHARACTER_HEIGHT(int);
#define BASE ((Word *)0x70000000)
static inline Word *bank(int n) { return n ? (Word *)0x70002100 : (Word *)0x70000100; }
/* DEBT(REG): retail addresses the TEX0/ALPHA header quadwords through a3. */
#define ad(w, val, reg)                                                                                            \
    {                                                                                                              \
        register Word *header __asm__("$7") = (w);                                                                 \
        header->d[0] = (val);                                                                                      \
        header->d[1] = (reg);                                                                                      \
    }
#define kick(ch, w)                                                                                                    \
    {                                                                                                                  \
        sceGsSyncPath(0, 0);                                                                                           \
        sceDmaSend(ch, DMA_SCRATCHPAD_CHAIN(w));                                                                      \
    }
/* blend the neutral (vf5) and target (vf6) colors by weight into output */
static inline void blend_vertex_color(Vec output, float weight)
{
    OVL_BLEND_VF5_VF6(output, weight);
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
        /* STQ */ \
        OVL_LOAD_STQ_VF31(f, st); \
        VU0_SQC2(31, 0, out); \
        out++;                                                                                                         \
        /* RGBA: the blended color lit by the vertex normal */ \
        OVL_PUT_LIT_RGBA(out, normals[face->normal[k]], color); \
        out++;                                                                                                         \
        /* XYZF with the vertex fog in w */ \
        OVL_FOG_XYZF_VF31(f, fog[face->vertex[k]]); \
        VU0_SQC2(31, 0, out); \
        out++;                                                                                                         \
    }

void DRAW_HEIGHT_BAND_MESH(P1Chr *character, MdcHdr *mesh, Matrix world, Matrix normal, Matrix light, Vec targetColor, float progress, float fade) {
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
    MdcModelEntry *e;
    int i = 0, j, next, slot;
    DmaChannel *ch;
    Vec *normals, *projected, *worldPoints;
    float *fog;
    int which, num;
    Word *out, *base;
    MdcModelEntry *entries = mesh->entries;
    int k;
    sceGsSyncPath(0, 0);
    Ch_TextureLoadImage(character, -1);
    Ch_TextureLoadClut(character, -1);
    sceGsSyncPath(0, 0);
    DEPTH_PARAMS(depth, fogColor);
    ch = sceDmaGetChan(2);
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
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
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
        out = (i & 1) == 0 ? (Word *)0x70000100 : (Word *)0x70002100;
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
    VU0_SET_I_255();
    VU0_LQC2(7, 0, depth);
    VU0_SET_GUARD_BAND(20);
    OVL_ZERO_VF21();
    OVL_LOAD_ROWS4(13, 14, 15, 16, light);
    VU0_LQC2(5, 0, neutral);
    VU0_LQC2(6, 0, targetColor);
    out = bank(0);
    base = out;
    out->q = 0;
    out->w[0] = 0x70000190;
    out++;
    num = which = 0;
    {
    for (k = 0, e = entries; k < mesh->count; e++, k++) {
        Submesh *sub = meshPart(e);
        /* The 32-byte group header has kind/count at +1/+2, TEX0 at +8 and ALPHA bytes at +0x10. */
        Group *group = meshGroups(sub);
        Vec *positions = meshVertices(sub);
        int remaining;
        normals = meshNormals(sub);
        projected = Sg_PacketGetPtr();
        worldPoints = (Vec *)((u8 *)Sg_PacketGetPtr() + 0x60000U);
        fog = (float *)((u8 *)Sg_PacketGetPtr() + 0xc0000U);
        multiply_matrix(object, world, e->mat);
        multiply_matrix(transform, view, object);
        multiply_matrix(transform, projection, transform);
        VU0_LOAD_MATRIX_ROWS(transform);
        PROJECT_POINTS(transform, positions, projected, sub->points, worldPoints, object, fog);
        multiply_matrix(transform, normal, e->mat);
        multiply_matrix(transform, lighting, transform);
        OVL_LOAD_ROWS3(9, 10, 11, transform);
        for (remaining = sub->faces; remaining > 0;) {
            Triangle *face;
            ad(BASE + 2, ((unsigned long)group->tex0[1] << 32) | group->tex0[0], 6);
            ad(BASE + 3, ((unsigned long)group->alpha[1] << 32) | group->alpha[0], 66);
            face = (Triangle *)(group + 1);
            {
                Word *packet = BASE;
                kick(ch, packet);
            }
            if (group->kind == 16)
                for (j = 0; j < group->count; j++, face++) {
                    unsigned flags;
                    /* DEBT(ORDER): projected[face->vertex[k]] flips addu operands due to sll canonicalization */
                    OVL_LOAD_CORNERS(face->vertex[0] * 16 + (uptr)projected, face->vertex[1] * 16 + (uptr)projected,
                                     face->vertex[2] * 16 + (uptr)projected);
                    OVL_FACE_NORMAL_LOADED_SPLIT(cross);
                    if (cross[2] >= 0)
                        continue;
                    OVL_OFF_SCREEN_SPLIT(flags);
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
    sceGsSyncPath(0, 0);
}
