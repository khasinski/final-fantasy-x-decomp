/* Mesh_09206_mesh_bounds bounds, vertex centroid and face normals, shared by 9206 and 9630. */
#include "vu0.h"
#include "ovl_resident.h"

extern void func_01B01A08(float *, float *, float *, float *);
extern void sceVu0DivVectorXYZ(float *, float *, float);

typedef struct {
    u8 pad0[4];
    s32 packet_offset, vertex_offset;
    u8 padC[4];
    s16 face_count;
} Mesh_09206_mesh_bounds;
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
typedef struct {
    s16 x, y, z;
} Vertex_09206_mesh_bounds;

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

void func_01B01550(Mesh_09206_mesh_bounds *mesh, float *min, float *max, float *center, float *unused)
{
    float a[4], b[4], c[4], face[4], normal[4];
    Batch *batch;
    Vertex_09206_mesh_bounds *verts;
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
    batch = (Batch *)((u8 *)mesh + mesh->packet_offset);
    verts = (Vertex_09206_mesh_bounds *)((u8 *)mesh + mesh->vertex_offset);
    normal[0] = 0.0f;
    normal[1] = 0.0f;
    normal[2] = 0.0f;
    normal[3] = 0.0f;
    count = mesh->face_count;
    while (count > 0) {
        TriangleRecord *triangle = (TriangleRecord *)(batch + 1);
        if (batch->type == 3) {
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

                func_01B01A08(face, a, b, c);
                __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
                __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(face) : "memory");
                __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2");
                __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(normal) : "memory");
            }
        }
        count -= batch->face_count;
        batch = (Batch *)triangle;
    }
    sceVu0DivVectorXYZ(center, center, mesh->face_count * 3.0f);
    sceVu0Normalize(normal, normal);
}
