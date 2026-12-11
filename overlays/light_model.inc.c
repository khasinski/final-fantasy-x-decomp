/* Mesh lighting pass shared by overlays 09478 (0x01B033D0) and 09654 (0x01B02F90).
 * For every model part: transform its vertices by world * part matrix (tracking the bounding box), rebase the
 * triangle position indices by the running vertex total, and light each triangle corner normal through
 * light_basis * light_world * part matrix and the colour matrix into one RGBA colour. Returns the vertex total.
 * Each VU0 sequence is one straight-line asm block (tier 1.5), as in the original code. */
#include "vu0.h"
#include "ffx/mdc_model.h"

typedef float Vec[4] __attribute__((aligned(16)));
typedef Vec Matrix[4];
typedef struct {
    u32 unused, packet_offset, position_offset, normal_offset;
    s16 triangles, vertices;
} Mesh;
typedef struct { u16 position[3]; u8 pad06[14]; u16 normal[3], pad1A; } Triangle;
typedef struct { u8 unused; s8 type; s16 count; u8 pad04[28]; } Packet;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { u8 low_byte, upper_bytes[3]; } VuChannel;

extern void COLOR_MATRIX(Matrix *);
extern void LIGHT_MATRIX(Matrix *);

#define MUL_COL(o) \
    "lqc2 $vf27, " #o "(%2)\n\tvmulax.xyzw ACC, $vf31, $vf27x\n\tvmadday.xyzw ACC, $vf30, $vf27y\n\t" \
    "vmaddaz.xyzw ACC, $vf29, $vf27z\n\tvmaddw.xyzw $vf26, $vf28, $vf27w\n\tsqc2 $vf26, " #o "(%0)\n\t"

/* Tier 1.5: dst = left * right (4x4, one straight-line VU0 block). */
#define MAT_MUL(dst, left, right) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 16(%1)\n\tlqc2 $vf29, 32(%1)\n\tlqc2 $vf28, 48(%1)\n\t" \
                     MUL_COL(0) MUL_COL(16) MUL_COL(32) MUL_COL(48) \
                     : : "r"(dst), "r"(left), "r"(right) : "memory")

/* Tier 1.5: out = vf1..vf4 * position (one VU0 block). */
#define TRANSFORM_POINT(out, pos) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tvmulax.xyzw ACC, $vf1, $vf31x\n\tvmadday.xyzw ACC, $vf2, $vf31y\n\t" \
                     "vmaddaz.xyzw ACC, $vf3, $vf31z\n\tvmaddw.xyzw $vf30, $vf4, $vf31w\n\tsqc2 $vf30, 0(%0)" \
                     : : "r"(out), "r"(pos) : "memory")

/* Tier 1.5: rgba = min(max(color_matrix * max(light * normal, 0) * 128, 0), I) as integers (one VU0 block). */
#define SHADE_NORMAL(rgba, normal) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tvmulax.xyzw ACC, $vf9, $vf31x\n\tvmadday.xyzw ACC, $vf10, $vf31y\n\t" \
                     "vmaddz.xyzw $vf30, $vf11, $vf31z\n\tvmaxx.xyz $vf30, $vf30, $vf0x\n\t" \
                     "vmulax.xyzw ACC, $vf13, $vf30x\n\tvmadday.xyzw ACC, $vf14, $vf30y\n\t" \
                     "vmaddaz.xyzw ACC, $vf15, $vf30z\n\tvmaddw.xyzw $vf30, $vf16, $vf0w\n\t" \
                     "vmul.xyzw $vf30, $vf30, $vf19\n\tvmaxx.xyz $vf30, $vf30, $vf0x\n\t" \
                     "vminii.xyz $vf30, $vf30, I\n\tvftoi0.xyzw $vf30, $vf30\n\tsqc2 $vf30, 0(%0)" \
                     : : "r"(rgba), "r"(normal) : "memory")

/* Tier 1.5: vf13..vf16 = the colour matrix rows (one VU0 block). */
#define LOAD_COLOR_ROWS(m) \
    __asm__ volatile("lqc2 $vf13, 0(%0)\n\tlqc2 $vf14, 16(%0)\n\tlqc2 $vf15, 32(%0)\n\tlqc2 $vf16, 48(%0)" \
                     : : "r"(m) : "memory")

/* Tier 1.5: vf9..vf11 = the first three rows of the light transform (one VU0 block). */
#define LOAD_LIGHT_ROWS(m) \
    __asm__ volatile("lqc2 $vf9, 0(%0)\n\tlqc2 $vf10, 16(%0)\n\tlqc2 $vf11, 32(%0)" : : "r"(m) : "memory")

int LIGHT_MODEL(MdcHdr *model, Matrix *world, Vec *out, float *minimum,
                float *maximum, Matrix *light_world, Color *colors)
{
    Matrix transform;
    Matrix color_matrix;
    Matrix light_matrix;
    Vec scale;
    VuChannel rgba[4] __attribute__((aligned(16)));
    int total;
    int part_index;
    MdcModelEntry *part;

    COLOR_MATRIX(&color_matrix);
    LIGHT_MATRIX(&light_matrix);
    total = 0;
    part = model->entries;
    minimum[0] = 20000.0f;
    minimum[1] = 20000.0f;
    minimum[2] = 20000.0f;
    maximum[0] = -20000.0f;
    maximum[1] = -20000.0f;
    maximum[2] = -20000.0f;
    /* DEBT(REG): I = 255.0f is set through a fixed $a3 inside one asm block in the original code. */
    __asm__ volatile("lui $7, 0x437f\n\tctc2 $7, $vi21" : : : "$7");
    LOAD_COLOR_ROWS(&color_matrix);
    scale[0] = 128.0f;
    scale[1] = 128.0f;
    scale[2] = 128.0f;
    scale[3] = 128.0f;
    VU0_LQC2(19, 0, scale);

    for (part_index = 0; part_index < model->count; part_index++, part++) {
        Mesh *mesh = (Mesh *)part->pkt;
        Packet *packet = (Packet *)((u8 *)mesh + mesh->packet_offset);
        Vec *positions = (Vec *)((u8 *)mesh + mesh->position_offset);
        Vec *normals = (Vec *)((u8 *)mesh + mesh->normal_offset);
        int remaining, i;

        MAT_MUL(&transform, world, part->mat);
        VU0_LOAD_MATRIX_ROWS(&transform);
        for (i = 0; i < mesh->vertices; i++, out++, positions++) {
            TRANSFORM_POINT(out, positions);
            if (minimum[0] > (*out)[0]) minimum[0] = (*out)[0];
            if (minimum[1] > (*out)[1]) minimum[1] = (*out)[1];
            if (minimum[2] > (*out)[2]) minimum[2] = (*out)[2];
            if (maximum[0] < (*out)[0]) maximum[0] = (*out)[0];
            if (maximum[1] < (*out)[1]) maximum[1] = (*out)[1];
            if (maximum[2] < (*out)[2]) maximum[2] = (*out)[2];
        }
        MAT_MUL(&transform, light_world, part->mat);
        MAT_MUL(&transform, &light_matrix, &transform);
        LOAD_LIGHT_ROWS(&transform);
        remaining = mesh->triangles;
        while (remaining > 0) {
            Triangle *tri = (Triangle *)(packet + 1);
            if (packet->type == 16) {
                for (i = 0; i < packet->count; i++, tri++) {
                    tri->position[0] += total;
                    tri->position[1] += total;
                    tri->position[2] += total;
                    SHADE_NORMAL(rgba, &normals[tri->normal[0]]);
                    colors[0].r = rgba[0].low_byte;
                    colors[0].g = rgba[1].low_byte;
                    colors[0].b = rgba[2].low_byte;
                    colors[0].a = 128;
                    SHADE_NORMAL(rgba, &normals[tri->normal[1]]);
                    colors[1].r = rgba[0].low_byte;
                    colors[1].g = rgba[1].low_byte;
                    colors[1].b = rgba[2].low_byte;
                    colors[1].a = 128;
                    SHADE_NORMAL(rgba, &normals[tri->normal[2]]);
                    colors[2].r = rgba[0].low_byte;
                    colors[2].g = rgba[1].low_byte;
                    colors[2].b = rgba[2].low_byte;
                    colors[2].a = 128;
                    colors += 3;
                }
            }
            remaining -= packet->count;
            packet = (Packet *)tri;
        }
        total += mesh->vertices;
    }
    return total;
}
