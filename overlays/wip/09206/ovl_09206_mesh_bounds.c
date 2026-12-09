/* Mesh bounds, vertex centroid and face normals. 9206:1550, with a second layout in 9630.
 * Unmatched. DEBT(REG): The original computes three vertex addresses from independent
 * copies of each index. At function offsets 0x1bc and 0x2b4 retail multiplies
 * a1 by a3 into v0, then copies a1 into v1. Both instructions read the index
 * independently. The following address addition consumes v0. GCC can schedule
 * the copy while the multiply waits for the stride and first centroid load.
 */
#include "vu0.h"

extern void func_01B01A08(float *, float *, float *, float *);
extern void func_002DCEC8(float *, float *);
extern void func_002DCFD8(float *, float *, float);

typedef struct {
    u8 pad0[4];
    s32 prim, vert;
    u8 padC[4];
    s16 count;
} Mesh;
typedef struct {
    u8 pad;
    s8 type;
    u16 n;
} Batch;
typedef struct {
    s16 x, y, z;
} Vertex;

static inline void extend_bounds(float *v, float *min, float *max, float min_x)
{
    if (min_x > v[0])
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
/* The first vertex initializes the bounds comparison while subsequent vertices
 * contribute the preceding point to the running centroid. The separate register
 * copies preserve the three independent six-byte address calculations. */
static inline void load_first_vertex(float *v, Vertex *verts, unsigned index, float *min, float *max)
{
    int x, z, vertex_stride;
    /* DEBT(REG): Keep y in $4 for the assignment from x. */
    register int y __asm__("$4");
    /* DEBT(REG): Keep px in $5 for the assignment from (Vertex *)((u8 *)verts + x * vertex_stride). */
    register Vertex *px __asm__("$5");
    Vertex *py;
    /* DEBT(REG): Keep pz in $6 for the assignment from (Vertex *)((u8 *)verts + z * vertex_stride). */
    register Vertex *pz __asm__("$6");
    float vertex_y;
    /* DEBT(REG): Keep vertex_x_raw in $3 for the assignment from px->x. */
    register int vertex_x_raw __asm__("$3");
    /* DEBT(REG): Keep vertex_y_raw in $7 for the assignment from py->y. */
    register int vertex_y_raw __asm__("$7");
    int vertex_z_raw;
    float min_x;
    min_x = min[0];
    x = index;
    /* DEBT(ORDER): Keep x live across this point. */
    __asm__("" : "+r"(x));
    vertex_stride = sizeof(Vertex);
    /* DEBT(ORDER): Require min_x at this point to constrain instruction scheduling. */
    __asm__("" : : "f"(min_x));
    y = x;
    /* DEBT(ORDER): Keep y live across this point. */
    __asm__("" : "+r"(y));
    z = y;
    /* DEBT(ORDER): Keep z live across this point. */
    __asm__("" : "+r"(z));
    px = (Vertex *)((u8 *)verts + x * vertex_stride);
    /* DEBT(ORDER): Keep px live across this point. */
    __asm__("" : "+r"(px));
    py = (Vertex *)((u8 *)verts + y * vertex_stride);
    pz = (Vertex *)((u8 *)verts + z * vertex_stride);
    /* DEBT(ORDER): Keep pz live across this point. */
    __asm__("" : "+r"(pz));
    vertex_y_raw = py->y;
    vertex_y = vertex_y_raw;
    vertex_x_raw = px->x;
    vertex_z_raw = pz->z;
    v[0] = vertex_x_raw;
    v[1] = vertex_y;
    v[2] = vertex_z_raw;
    extend_bounds(v, min, max, min_x);
}
static inline int load_next_vertex(float *v, Vertex *verts, unsigned index, int stride, float *previous,
                                   float *min, float *max, float *sum)
{
    int x, y;
    /* DEBT(REG): Keep z in $4 for the assignment from y. */
    /* DEBT(REG): Keep vertex_stride in $7 for the assignment from stride. */
    register int z __asm__("$4"), vertex_stride __asm__("$7");
    /* DEBT(REG): Keep px in $5 for the assignment from (Vertex *)((u8 *)verts + x * vertex_stride). */
    register Vertex *px __asm__("$5");
    /* DEBT(REG): Keep py in $3 for the assignment from (Vertex *)((u8 *)verts + y * vertex_stride). */
    register Vertex *py __asm__("$3");
    Vertex *pz;
    float vertex_y;
    int vertex_x_raw;
    /* DEBT(REG): Keep vertex_y_raw in $6 for the assignment from py->y. */
    register int vertex_y_raw __asm__("$6");
    int vertex_z_raw;
    /* DEBT(REG): Keep sum_x in $f0 for the assignment from sum[0]. */
    register float sum_x __asm__("$f0");
    /* DEBT(REG): Keep sum_y in $f1 for the assignment from ((volatile float *)sum)[1]. */
    register float sum_y __asm__("$f1");
    float sum_z;
    sum_x = sum[0];
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to sum_y. */
    sum_y = ((volatile float *)sum)[1];
    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to sum_z. */
    sum_z = ((volatile float *)sum)[2];
    x = index;
    vertex_stride = stride;
    /* DEBT(ORDER): Keep vertex_stride live across this point with x, sum_x available. */
    __asm__("" : "+r"(vertex_stride) : "r"(x), "f"(sum_x));
    y = x;
    /* DEBT(ORDER): Keep y live across this point. */
    __asm__("" : "+r"(y));
    z = y;
    /* DEBT(ORDER): Keep z live across this point with sum_z available. */
    __asm__("" : "+r"(z) : "f"(sum_z));
    sum_x += previous[0];
    sum_y += previous[1];
    sum_z += previous[2];
    px = (Vertex *)((u8 *)verts + x * vertex_stride);
    /* DEBT(ORDER): Keep px live across this point with sum_y available. */
    __asm__("" : "+r"(px) : "f"(sum_y));
    py = (Vertex *)((u8 *)verts + y * vertex_stride);
    sum[0] = sum_x;
    sum[1] = sum_y;
    sum[2] = sum_z;
    pz = (Vertex *)((u8 *)verts + z * vertex_stride);
    vertex_y_raw = py->y;
    vertex_y = vertex_y_raw;
    vertex_x_raw = px->x;
    vertex_z_raw = pz->z;
    v[0] = vertex_x_raw;
    v[1] = vertex_y;
    v[2] = vertex_z_raw;
    extend_bounds(v, min, max, min[0]);

    return vertex_stride;
}
void func_01B01550(Mesh *mesh, float *min, float *max, float *center, float *unused)
{
    float a[4], b[4], c[4], face[4], normal[4];
    Batch *batch;
    Vertex *verts;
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
    batch = (Batch *)((u8 *)mesh + mesh->prim);
    verts = (Vertex *)((u8 *)mesh + mesh->vert);
    normal[0] = 0.0f;
    normal[1] = 0.0f;
    normal[2] = 0.0f;
    normal[3] = 0.0f;
    count = mesh->count;
    while (count > 0) {
        /* DEBT(REG): Keep p in $19 for the test (i = 0; i < (s16)batch->n; i++, p += 40). */
        register u8 *p __asm__("$19") = (u8 *)batch + 16;
        if (batch->type == 3) {
            /* DEBT(ORDER): Keep the batch-count reload after the cursor setup. */
            /* DEBT(ORDER): Prevent memory operations from moving across this point. */
            __asm__ volatile("" : : : "memory");
            for (i = 0; i < (s16)batch->n; i++, p += 40) {
                int stride;
                load_first_vertex(a, verts, *(u16 *)(p + 12), min, max);
                stride = load_next_vertex(b, verts, *(u16 *)(p + 14), sizeof(Vertex), a, min, max, center);
                load_next_vertex(c, verts, *(u16 *)(p + 16), stride, b, min, max, center);
                center[0] += c[0];
                center[1] += c[1];
                center[2] += c[2];
                func_01B01A08(face, a, b, c);
                VU0_LQC2(1, 0, normal);
                VU0_LQC2(2, 0, face);
                VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
                VU0_SQC2(1, 0, normal);
            }
        }
        count -= (s16)batch->n;
        batch = (Batch *)p;
    }
    func_002DCFD8(center, center, mesh->count * 3.0f);
    func_002DCEC8(normal, normal);
}
