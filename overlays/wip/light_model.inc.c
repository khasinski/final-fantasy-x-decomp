#include "vu0.h"

typedef float Vec[4];
typedef Vec Matrix[4];
typedef struct {
    u32 unused, packet_offset, position_offset, normal_offset;
    s16 triangles, vertices;
} Mesh;
typedef struct { Mesh *mesh; Matrix *matrix; u32 reserved[2]; } Part;
typedef struct { u32 unused; u16 count; u8 pad06[10]; Part parts[0]; } Model;
typedef struct { u16 position[3]; u8 pad06[14]; u16 normal[3], pad1A; } Triangle;
typedef struct { u8 unused; s8 type; s16 count; u8 pad04[28]; } Packet;
typedef struct { u8 r, g, b, a; } Color;
/* VU ftoi0 produces one little-endian 32-bit lane per channel. */
typedef struct { u8 low_byte, upper_bytes[3]; } VuChannel;

extern void COLOR_MATRIX(Matrix *);
extern void LIGHT_MATRIX(Matrix *);

/* Transform one column of the right-hand matrix and store it at the same offset. */
#define MUL_COLUMN(offset) do { \
    VU0_LQC2(27, offset, right); \
    VU0_OP("vmulax.xyzw ACC, $vf31, $vf27x"); \
    VU0_OP("vmadday.xyzw ACC, $vf30, $vf27y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf29, $vf27z"); \
    VU0_OP("vmaddw.xyzw $vf26, $vf28, $vf27w"); \
    VU0_SQC2(26, offset, dst); \
} while (0)

static inline void multiply(Matrix *dst, Matrix *left, Matrix *right)
{
    VU0_LQC2(31, 0, left);
    VU0_LQC2(30, 16, left);
    VU0_LQC2(29, 32, left);
    VU0_LQC2(28, 48, left);
    MUL_COLUMN(0);
    MUL_COLUMN(16);
    MUL_COLUMN(32);
    MUL_COLUMN(48);
}

static inline void shade(Color *dst, Vec *normal, VuChannel *rgba)
{
    VU0_LQC2(31, 0, normal);
    VU0_OP("vmulax.xyzw ACC, $vf9, $vf31x");
    VU0_OP("vmadday.xyzw ACC, $vf10, $vf31y");
    VU0_OP("vmaddz.xyzw $vf30, $vf11, $vf31z");
    VU0_OP("vmaxx.xyz $vf30, $vf30, $vf0x");
    VU0_OP("vmulax.xyzw ACC, $vf13, $vf30x");
    VU0_OP("vmadday.xyzw ACC, $vf14, $vf30y");
    VU0_OP("vmaddaz.xyzw ACC, $vf15, $vf30z");
    VU0_OP("vmaddw.xyzw $vf30, $vf16, $vf0w");
    VU0_OP("vmul.xyzw $vf30, $vf30, $vf19");
    VU0_OP("vmaxx.xyz $vf30, $vf30, $vf0x");
    VU0_OP("vminii.xyz $vf30, $vf30, I");
    VU0_OP("vftoi0.xyzw $vf30, $vf30");
    VU0_SQC2(30, 0, rgba);
    dst->r = rgba[0].low_byte;
    dst->g = rgba[1].low_byte;
    dst->b = rgba[2].low_byte;
    dst->a = 128;
}

/* Keep the register binding local, so the compiler tracks the pointer across calls. */
/* DEBT(ORDER): HOLD_POINTER constrains the lifetime of type, pointer, reg. */
#define HOLD_POINTER(type, pointer, reg) { \
    /* DEBT(REG): Bind value to the register selected by the macro parameter $ #reg. */ \
    register type value __asm__("$" #reg) = pointer; \
    /* DEBT(ORDER): Keep value live across this point. */ \
    __asm__("" : "+r"(value)); \
    pointer = value; \
}

int LIGHT_MODEL(Model *model, Matrix *world, Vec *out, float *minimum,
                  float *maximum, Matrix *light_world, Color *colors)
{
    Matrix transform, color_matrix, light_matrix;
    Matrix *light_basis;
    Vec scale __attribute__((aligned(16)));
    VuChannel rgba[4] __attribute__((aligned(16)));
    /* DEBT(REG): Keep total in $14 for the assignment from 0. */
    register int total __asm__("$14");

    int part_index;
    /* DEBT(REG): Keep part in $11 for the assignment from model->parts. */
    register Part *part __asm__("$11");

    /* DEBT(ORDER): HOLD_POINTER constrains the lifetime of Matrix *, world, 30. */
    /* DEBT(REG): Keep world in $30 for its use after HOLD_POINTER. */
    HOLD_POINTER(Matrix *, world, 30);
    /* DEBT(ORDER): HOLD_POINTER constrains the lifetime of Model *, model, 21. */
    /* DEBT(REG): Keep model in $21 for its use after HOLD_POINTER. */
    HOLD_POINTER(Model *, model, 21);
    COLOR_MATRIX(&color_matrix);
    light_basis = &light_matrix;
    /* DEBT(ORDER): HOLD_POINTER constrains the lifetime of Matrix *, light_basis, 22. */
    /* DEBT(REG): Keep light_basis in $22 for its use after HOLD_POINTER. */
    HOLD_POINTER(Matrix *, light_basis, 22);
    LIGHT_MATRIX(light_basis);
    /* DEBT(ORDER): HOLD_POINTER constrains the lifetime of float *, minimum, 20. */
    /* DEBT(REG): Keep minimum in $20 for its use after HOLD_POINTER. */
    HOLD_POINTER(float *, minimum, 20);
    /* DEBT(ORDER): HOLD_POINTER constrains the lifetime of float *, maximum, 19. */
    /* DEBT(REG): Keep maximum in $19 for its use after HOLD_POINTER. */
    HOLD_POINTER(float *, maximum, 19);
    /* DEBT(ORDER): HOLD_POINTER constrains the lifetime of Vec *, out, 18. */
    /* DEBT(REG): Keep out in $18 for its use after HOLD_POINTER. */
    HOLD_POINTER(Vec *, out, 18);
    total = 0;
    minimum[0] = 20000.0f;
    minimum[1] = 20000.0f;
    minimum[2] = 20000.0f;
    maximum[0] = -20000.0f;
    maximum[1] = -20000.0f;
    maximum[2] = -20000.0f;
    /* DEBT(REG): Keep clamp in $7 for the value 0x437f0000. */
    { register u32 clamp __asm__("$7") = 0x437f0000; VU0_CTC2(21, clamp); }
    VU0_LQC2(13, 0, &color_matrix);
    VU0_LQC2(14, 16, &color_matrix);
    VU0_LQC2(15, 32, &color_matrix);
    VU0_LQC2(16, 48, &color_matrix);
    scale[0] = 128.0f;
    scale[1] = 128.0f;
    scale[2] = 128.0f;
    scale[3] = 128.0f;
    VU0_LQC2(19, 0, scale);

    part = model->parts;
    /* DEBT(ORDER): HOLD_POINTER constrains the lifetime of Model *, model, 21. */
    /* DEBT(REG): Keep model in $21 for its use after HOLD_POINTER. */
    HOLD_POINTER(Model *, model, 21);
    for (part_index = 0; part_index < model->count;) {
        /* DEBT(REG): Keep mesh in $10 for the assignment to Vec *normals. */
        register Mesh *mesh __asm__("$10") = part->mesh;
        /* DEBT(REG): Keep packet in $9 for the test (packet->type == 16). */
        register Packet *packet __asm__("$9") = (Packet *)((u8 *)mesh + mesh->packet_offset);

        Vec *positions = (Vec *)((u8 *)mesh + mesh->position_offset);
        Vec *normals = (Vec *)((u8 *)mesh + mesh->normal_offset);
        /* DEBT(REG): Keep next_part_index in $16 for the assignment from part_index + 1. */
        register int next_part_index __asm__("$16");
        int remaining, i;

        next_part_index = part_index + 1;
        {
            /* DEBT(REG): Keep part_matrix in $5 for the multiply operands. */
            register Matrix *part_matrix __asm__("$5") = part->matrix;
            /* DEBT(ORDER): Keep part_matrix live across this point. */
            __asm__("" : "+r"(part_matrix));
            multiply(&transform, world, part_matrix);
        }
        VU0_LQC2(1, 0, &transform);
        VU0_LQC2(2, 16, &transform);
        VU0_LQC2(3, 32, &transform);
        VU0_LQC2(4, 48, &transform);
        for (i = 0; i < mesh->vertices; i++, out++, positions++) {
            VU0_LQC2(31, 0, positions);
            VU0_OP("vmulax.xyzw ACC, $vf1, $vf31x");
            VU0_OP("vmadday.xyzw ACC, $vf2, $vf31y");
            VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf31z");
            VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
            VU0_SQC2(30, 0, out);
            if (minimum[0] > (*out)[0]) minimum[0] = (*out)[0];
            if (minimum[1] > (*out)[1]) minimum[1] = (*out)[1];
            if (minimum[2] > (*out)[2]) minimum[2] = (*out)[2];
            if (maximum[0] < (*out)[0]) maximum[0] = (*out)[0];
            if (maximum[1] < (*out)[1]) maximum[1] = (*out)[1];
            if (maximum[2] < (*out)[2]) maximum[2] = (*out)[2];
        }
        multiply(&transform, light_world, part->matrix);
        multiply(&transform, light_basis, &transform);
        VU0_LQC2(9, 0, &transform);
        VU0_LQC2(10, 16, &transform);
        VU0_LQC2(11, 32, &transform);
        remaining = mesh->triangles;
        while (remaining > 0) {
            /* DEBT(REG): Keep tri in $6 for the test (i = 0; i < packet->count; i++, tri++). */
            register Triangle *tri __asm__("$6") = (Triangle *)(packet + 1);
            if (packet->type == 16) {
                for (i = 0; i < packet->count; i++, tri++) {
                    tri->position[0] += total;
                    tri->position[1] += total;
                    tri->position[2] += total;
                    shade(colors, &normals[tri->normal[0]], rgba);
                    colors++;
                    shade(colors, &normals[tri->normal[1]], rgba);
                    colors++;
                    shade(colors, &normals[tri->normal[2]], rgba);
                    colors++;
                }
            }
            remaining -= packet->count;
            packet = (Packet *)tri;
        }
        total += mesh->vertices;
        part++;
        part_index = next_part_index;
    }
    return total;
}
