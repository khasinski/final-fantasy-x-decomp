#ifndef FFX_09475_TRIANGLE_SELECTION_H
#define FFX_09475_TRIANGLE_SELECTION_H
#include "shared/draw/mesh/textured_mesh_geometry.h"

typedef MeshVector Vec;
typedef Vec Matrix[4];

typedef struct {
    Matrix *matrix;
    Vec *vertices;
    const Triangle *triangle;
} Hit;

/* Retained by each attached actor, including its mesh transform and original vertices. */
typedef struct {
    Vec rotation, direction;
    Matrix *matrix;
    Vec *points[3];
} Selected;

extern MdcHdr *g_target_mdc;
s32 kozuka_project_target_bounds(MdcHdr *model, Matrix transform, Vec *projected, float *low, float *high);
s32 kozuka_filter_hit_triangles(Hit *out, float *reference, float *low, float *high, Vec *projected, float radius,
                  int trim_height, int filter_angles, int cull);
s32 kozuka_find_hit_triangles(Hit *out, Matrix transform, float *reference);
#endif
