/* Select nearby triangles from a model's transformed vertex buffer. */
#include "vu0.h"

#include "triangle_selection.h"

extern float vec3_distance(float *, float *);
extern void func_01B01938(float *, float *, float *, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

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
    MdcModelEntry *entry;
    Vec center, origin, angles, direction, normal;
    MdcHdr *mesh;
    float height;
    Vec *vertices;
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
            Submesh *sub = meshPart(entry);
            Group *prim = meshGroups(sub);
            int rem = sub->faces;
            vertices = meshVertices(sub);
            while (rem > 0) {
                Triangle *tri = (Triangle *)(prim + 1);
                if (prim->kind == 0x10) {
                    int j = 0;
                    if (j < prim->count) {
                        float *direction_ptr = direction;
                        float *normal_ptr = normal;
                        /* DEBT(ORDER): Require normal_ptr, direction_ptr at this point to constrain instruction scheduling. */
                        __asm__("" :  : "r"(direction_ptr));
                        do {
                            float *a = projected[tri->vertex[0]], *b = projected[tri->vertex[1]],
                                  *c = projected[tri->vertex[2]];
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
                            if (radius < vec3_distance(reference, center))
                                continue;
                            func_01B01938(direction_ptr, a, b, c);
                            MUL_XYZ(direction_ptr, 0x447A0000);
                            vec3_dir_to_pitch_yaw(angles, origin, direction_ptr);
                            if (filter_angles == 1) {
                                if (angles[1] > 0.62831855f || angles[1] < -1.2566371f)
                                    continue;
                                if (angles[0] > 1.2566371f || angles[0] < -1.2566371f)
                                    continue;
                            }
                            if (center[1] <= height) {
                                total++;
                                out->matrix = entry->mat;
                                out->vertices = vertices;
                                out->triangle = tri;
                                out++;
                            }
                        } while (j++, tri++, j < prim->count);
                    }
                }
                rem -= prim->count;
                prim = (Group *)tri;
            }
            projected += sub->points;
        }
    }
    return total;
}
