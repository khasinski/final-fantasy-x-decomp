/* Mesh bounds, vertex centroid and face normals, shared by 09206 and 09630. */
#include "omd_triangle.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
#include "ffx/omd_type.h"

extern void tri_calc_normal(float *, float *, float *, float *);
extern void sceVu0DivVectorXYZ(float *, float *, float);

typedef struct {
    u8 pad;
    s8 type;
    s16 face_count;
    u8 reserved[12];
} Batch;
typedef struct {
    u8 reserved00[12];
    u16 vertex_index[3];
    u8 reserved12[22];
} TriangleRecord;

static inline void extend_bounds(float *v, float *min, float *max)
{
    if (min[0] > v[0])
        min[0] = v[0];
    if (min[1] > v[1])
        min[1] = v[1];
    if (min[2] > v[2])
        min[2] = v[2];
    if (max[0] < v[0])
        max[0] = v[0];
    if (max[1] < v[1])
        max[1] = v[1];
    if (max[2] < v[2])
        max[2] = v[2];
}

void mesh_calc_bounds_center(MeshHeader *mesh, float *min, float *max, float *center, float *unused)
{
    float a[4], b[4], c[4], face[4], normal[4];
    Batch *batch;
    MeshVertex *verts;
    int count, i;
    min[0] = 20000.0f;
    min[1] = 20000.0f;
    min[2] = 20000.0f;
    max[0] = -20000.0f;
    max[1] = -20000.0f;
    max[2] = -20000.0f;
    center[0] = 0.0f;
    center[1] = 0.0f;
    center[2] = 0.0f;
    batch = (Batch *)((u8 *)mesh + mesh->primOffset);
    verts = (MeshVertex *)((u8 *)mesh + mesh->vertexOffset);
    normal[0] = 0.0f;
    normal[1] = 0.0f;
    normal[2] = 0.0f;
    normal[3] = 0.0f;
    count = mesh->primCount;
    while (count > 0) {
        TriangleRecord *triangle = (TriangleRecord *)(batch + 1);
        if (batch->type == OMD_GT3L) {
            for (i = 0; i < batch->face_count; i++, triangle++) {
                a[0] = verts[triangle->vertex_index[0]].x;
                a[1] = verts[triangle->vertex_index[0]].y;
                a[2] = verts[triangle->vertex_index[0]].z;
                extend_bounds(a, min, max);
                center[0] += a[0];
                center[1] += a[1];
                center[2] += a[2];

                b[0] = verts[triangle->vertex_index[1]].x;
                b[1] = verts[triangle->vertex_index[1]].y;
                b[2] = verts[triangle->vertex_index[1]].z;
                extend_bounds(b, min, max);
                center[0] += b[0];
                center[1] += b[1];
                center[2] += b[2];

                c[0] = verts[triangle->vertex_index[2]].x;
                c[1] = verts[triangle->vertex_index[2]].y;
                c[2] = verts[triangle->vertex_index[2]].z;
                extend_bounds(c, min, max);
                center[0] += c[0];
                center[1] += c[1];
                center[2] += c[2];

                tri_calc_normal(face, a, b, c);
                OVL_ADD_XYZ_SPLIT(normal, normal, face);
            }
        }
        count -= batch->face_count;
        batch = (Batch *)triangle;
    }
    sceVu0DivVectorXYZ(center, center, mesh->primCount * 3.0f);
    sceVu0Normalize(normal, normal);
}
