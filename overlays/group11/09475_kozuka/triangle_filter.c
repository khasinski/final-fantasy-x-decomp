/* Select nearby triangles from a model's transformed vertex buffer. */
#include "vu0.h"

#include "triangle_selection.h"
#include "shared/draw/vu0_overlay.h"

extern float vec3_distance(float *, float *);
extern void tri_calc_normal(float *, float *, float *, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

/* out.xyz = a.xyz + b.xyz, w from a */
static __inline__ void vec_add(float *out, float *a, float *b)
{
    VU0_ADD_XYZ(out, a, b);
}

/* v.xyz /= divisor, given as the bits of a float */
static __inline__ void vec_div(float *v, int divisor)
{
    OVL_DIV_XYZ(v, v, divisor);
}

/* v.xyz *= scale, given as the bits of a float */
static __inline__ void vec_scale(float *v, int scale)
{
    OVL_SCALE_XYZ_INPLACE(v, scale);
}

/* Normal of the projected triangle; z < 0 when it faces the camera. */
static __inline__ void face_normal(float *normal, float *a, float *b, float *c)
{
    OVL_FACE_NORMAL_VF6(normal, a, b, c);
}

s32 kozuka_filter_hit_triangles(Hit *out, float *reference, float *low, float *high, Vec *projected, float radius,
                  int trim_height, int filter_angles, int cull) {
    MdcModelEntry *entry;
    Vec center, origin, angles, direction, normal;
    MdcHdr *mesh;
    float height;
    Vec *vertices;
    int total;
    mesh = g_target_mdc;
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
                    int j;

                    for (j = 0; j < prim->count; j++, tri++) {
                        float *a = projected[tri->vertex[0]], *b = projected[tri->vertex[1]],
                              *c = projected[tri->vertex[2]];
                        int visible;
                        if (cull == 1) {
                            face_normal(normal, a, b, c);
                            visible = normal[2] < 0.0f;
                        } else
                            visible = 1;
                        if (visible != 1)
                            continue;
                        vec_add(center, a, b);
                        vec_add(center, center, c);
                        vec_div(center, 0x40400000); /* 3.0f */
                        center[3] = 1.0f;
                        if (radius < vec3_distance(reference, center))
                            continue;
                        tri_calc_normal(direction, a, b, c);
                        vec_scale(direction, 0x447A0000); /* 1000.0f */
                        vec3_dir_to_pitch_yaw(angles, origin, direction);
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
