/* Select nearby triangles from a model's transformed vertex buffer. */
#include "vu0.h"

#include "triangle_selection.h"
#include "vu0_overlay.h"

extern float vec3_distance(float *, float *);
extern void tri_calc_normal(float *, float *, float *, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

/* Add xyz, retaining w from the first vector. */
#define ADD_XYZ(out, a, b)                                                                         \
    VU0_ADD_XYZ(out, a, b)

/* Divide xyz by the scalar in the low word. */
#define DIV_XYZ(p, k)                                                                              \
    OVL_DIV_XYZ_INPLACE(p, k)

/* Multiply xyz by the scalar in the low word. */
#define MUL_XYZ(p, k)                                                                              \
    OVL_SCALE_XYZ_INPLACE(p, k)

s32 kozuka_filter_hit_triangles(Hit *out, float *reference, float *low, float *high, Vec *projected, float radius,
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
                                OVL_FACE_NORMAL_VF6(normal_ptr, a, b, c);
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
                            tri_calc_normal(direction_ptr, a, b, c);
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
