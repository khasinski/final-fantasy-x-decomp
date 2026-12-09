/* Select nearby triangles from a model's transformed vertex buffer. */
#include "vu0.h"

typedef float Vec[4];

typedef struct {
    u16 vertices[3];
    u8 pad06[0x16];
} Triangle;

typedef struct {
    u8 flags;
    s8 kind;
    s16 count;
    u8 pad04[0x1C];
} Primitive;

typedef struct {
    u32 unused, primitives, vertices, pad0C;
    s16 triangle_count, vertex_count;
} Submesh;

typedef struct {
    Submesh *submesh;
    void *matrix;
    u8 pad08[8];
} MeshEntry;

typedef struct {
    u32 unused;
    u16 count;
    u8 pad06[10];
    MeshEntry entries[1];
} Mesh;

typedef struct {
    void *matrix, *vertices;
    Triangle *triangle;
} Hit;

extern Mesh *D_01B0A070;
extern float func_01B071A0(float *, float *);
extern void func_01B01938(float *, float *, float *, float *);
extern void func_01B06FF8(float *, float *, float *);

/* Compute the triangle normal as the cross product of its edges. */
#define TRIANGLE_NORMAL(out, a, b, c)                                                              \
    __asm__ volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tlqc2 $vf3,0(%3)\n\tvsub.xyz "          \
                     "$vf4,$vf2,$vf1\n\tvsub.xyz $vf5,$vf3,$vf1\n\tvopmula.xyz "                   \
                     "ACC,$vf4,$vf5\n\tvopmsub.xyz $vf6,$vf5,$vf4\n\tsqc2 $vf6,0(%0)"              \
                     :                                                                             \
                     : "r"(out), "r"(a), "r"(b), "r"(c)                                            \
                     : "memory")

/* Add xyz, retaining w from the first vector. */
#define ADD_XYZ(out, a, b)                                                                         \
    __asm__ volatile(                                                                              \
        "lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)"         \
        :                                                                                          \
        : "r"(out), "r"(a), "r"(b)                                                                 \
        : "memory")

/* Divide xyz by the scalar in the low word. */
#define DIV_XYZ(p, k)                                                                              \
    __asm__ volatile("lqc2 $vf1,0(%0)\n\tqmtc2 %1,$vf2\n\tvdiv "                                   \
                     "Q,$vf0w,$vf2x\n\tvwaitq\n\tvmulq.xyz $vf1,$vf1,Q\n\tsqc2 $vf1,0(%0)"         \
                     :                                                                             \
                     : "r"(p), "r"(k)                                                              \
                     : "memory")

/* Multiply xyz by the scalar in the low word. */
#define MUL_XYZ(p, k)                                                                              \
    __asm__ volatile(                                                                              \
        "lqc2 $vf1,0(%0)\n\tqmtc2 %1,$vf2\n\tvmulx.xyz $vf1,$vf1,$vf2x\n\tsqc2 $vf1,0(%0)"         \
        :                                                                                          \
        : "r"(p), "r"(k)                                                                           \
        : "memory")

s32 func_01B01D80(Hit *out, float *reference, float *low, float *high, Vec *projected, float radius,
                  int trim_height, int filter_angles, int cull) {
    MeshEntry *entry;
    Vec center, origin, angles, direction, normal;
    Mesh *mesh;
    float height;
    u8 *vertices;
    int total;
    mesh = D_01B0A070;
    height = high[1] - low[1];
    if (trim_height == 1)
        height = low[1] + height * 0.9f;
    else
        height = height + low[1];
    origin[3] = 1.0f;
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    entry = mesh->entries;
    total = 0;
    {
        int i;
        for (i = 0; i < mesh->count; entry++, i++) {
            Submesh *sub = entry->submesh;
            Primitive *prim = (Primitive *)((u8 *)sub + sub->primitives);
            int rem = sub->triangle_count;
            vertices = (u8 *)sub + sub->vertices;
            while (rem > 0) {
                Triangle *tri = (Triangle *)(prim + 1);
                if (prim->kind == 0x10) {
                    int j = 0;
                    if (j < prim->count) {
                        /* DEBT(REG): Keep direction_ptr in $22 for the func_01B01938 operands. */
                        register float *direction_ptr __asm__("$22") = direction;
                        float *normal_ptr = normal;
                        /* DEBT(ORDER): Require normal_ptr, direction_ptr at this point to constrain instruction scheduling. */
                        __asm__("" : : "r"(normal_ptr), "r"(direction_ptr));
                        do {
                            float *a = projected[tri->vertices[0]], *b = projected[tri->vertices[1]],
                                  *c = projected[tri->vertices[2]];
                            int visible;
                            if (cull == 1) {
                                TRIANGLE_NORMAL(normal_ptr, a, b, c);
                                visible = normal[2] < 0.0f;
                            } else
                                visible = 1;
                            if (visible != 1)
                                continue;
                            ADD_XYZ(center, a, b);
                            ADD_XYZ(center, center, c);
                            {
                                /* DEBT(REG): Keep divisor in $3 for the DIV_XYZ operands. */
                                register int divisor __asm__("$3") = 0x40400000;
                                DIV_XYZ(center, divisor);
                            }
                            center[3] = 1.0f;
                            if (radius < func_01B071A0(reference, center))
                                continue;
                            func_01B01938(direction_ptr, a, b, c);
                            MUL_XYZ(direction_ptr, 0x447A0000);
                            func_01B06FF8(angles, origin, direction_ptr);
                            if (filter_angles == 1) {
                                if (angles[1] > 0.62831855f || angles[1] < -1.2566371f)
                                    continue;
                                if (angles[0] > 1.2566371f || angles[0] < -1.2566371f)
                                    continue;
                            }
                            if (center[1] <= height) {
                                total++;
                                out->matrix = entry->matrix;
                                out->vertices = vertices;
                                out->triangle = tri;
                                out++;
                            }
                        } while (j++, tri++, j < prim->count);
                    }
                }
                rem -= prim->count;
                prim = (Primitive *)tri;
            }
            projected += sub->vertex_count;
        }
    }
    return total;
}
