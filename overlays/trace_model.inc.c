/* Intersect a directed line with the triangles of a transformed model. */
#include "vu0.h"
#include "trail_trace.h"

extern TrailModelTrace TRACE_MODEL;

typedef TrailVector Vector;
typedef Vector Matrix[4];

#include "textured_mesh_geometry.h"

enum { TRIANGLE_PACKET = 16, END_PACKET = -1 };

typedef struct {
    Matrix world_to_mesh, mesh_to_world;
    Vector direction, origin, local_direction, local_origin;
    int padC0;
    MdcModelEntry *instance;
    Group *packet;
    Submesh *mesh;
    float selected_parameter;
    int hit;
    s16 triangles;
    u8 remaining;
    s8 select_minimum;
    int padDC;
} Trace;

extern Trace *op_spr_alloc(int);
extern void op_spr_free(int);
extern void sceVu0CopyVector(Vector, const Vector);
extern void sceVu0CopyMatrix(Matrix, Matrix);
extern void sceVu0InversMatrix(Matrix, Matrix);
extern void sceVu0ApplyMatrix(Vector, Matrix, const Vector);

/* INLINE_ASM: Hand-scheduled VU0 ray-triangle intersection and closest-hit update.
 * Evidence: VU pipeline-hazard vnop padding (6x after vdiv, 5x before each cfc2),
 * VU instructions (vsub.xyz) in .set noreorder branch delay slots, local absolute
 * `j` jump, and trapping `addi` (none emitted by ee-gcc 2.9).
 * Consumes ray in $vf1/$vf2, mesh_to_world in $vf9-$vf12, triangle vertices (v0, v1, v2),
 * trace state, and world-space hit output; updates trace->selected_parameter, trace->hit,
 * and *out on a closer hit. */
#define TRACE_TEST_TRIANGLE(v0, v1, v2, trace_ptr, hit_out) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2     $vf3, 0(%0)\n\t" \
        "lqc2     $vf4, 0(%1)\n\t" \
        "lqc2     $vf5, 0(%2)\n\t" \
        "vsub.xyz $vf31, $vf4, $vf3\n\t" \
        "vsub.xyz $vf30, $vf5, $vf4\n\t" \
        "vopmula.xyz ACC, $vf31, $vf30\n\t" \
        "vopmsub.xyz $vf6, $vf30, $vf31\n\t" \
        "vmul.xyz $vf29, $vf6, $vf1\n\t" \
        "vaddy.x  $vf29, $vf29, $vf29y\n\t" \
        "vaddz.x  $vf29, $vf29, $vf29z\n\t" \
        "vmul.xyz $vf28, $vf6, $vf3\n\t" \
        "vaddy.x  $vf28, $vf28, $vf28y\n\t" \
        "vaddz.x  $vf7, $vf28, $vf28z\n\t" \
        "vmul.xyz $vf28, $vf6, $vf2\n\t" \
        "vaddy.x  $vf28, $vf28, $vf28y\n\t" \
        "vaddz.x  $vf28, $vf28, $vf28z\n\t" \
        "vsub.x   $vf28, $vf28, $vf7\n\t" \
        "vdiv     Q, $vf28x, $vf29x\n\t" \
        "vsub.xyz $vf29, $vf3, $vf5\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vmulq.xyz $vf28, $vf1, Q\n\t" \
        "vsub.xyz $vf8, $vf2, $vf28\n\t" \
        "vsub.xyz $vf28, $vf8, $vf4\n\t" \
        "vopmula.xyz ACC, $vf31, $vf28\n\t" \
        "vopmsub.xyz $vf28, $vf28, $vf31\n\t" \
        "vmul.xyz $vf28, $vf6, $vf28\n\t" \
        "vaddy.x  $vf28, $vf28, $vf28y\n\t" \
        "vaddz.x  $vf28, $vf28, $vf28z\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2     $2, $vi17\n\t" \
        "andi     $2, $2, 0x80\n\t" \
        "bne      $2, $0, 3f\n\t" \
        "vsub.xyz $vf28, $vf8, $vf5\n\t" \
        "vopmula.xyz ACC, $vf30, $vf28\n\t" \
        "vopmsub.xyz $vf28, $vf28, $vf30\n\t" \
        "vmul.xyz $vf28, $vf6, $vf28\n\t" \
        "vaddy.x  $vf28, $vf28, $vf28y\n\t" \
        "vaddz.x  $vf28, $vf28, $vf28z\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2     $2, $vi17\n\t" \
        "andi     $2, $2, 0x80\n\t" \
        "bne      $2, $0, 3f\n\t" \
        "vsub.xyz $vf28, $vf8, $vf3\n\t" \
        "vopmula.xyz ACC, $vf29, $vf28\n\t" \
        "vopmsub.xyz $vf28, $vf28, $vf29\n\t" \
        "vmul.xyz $vf28, $vf6, $vf28\n\t" \
        "vaddy.x  $vf28, $vf28, $vf28y\n\t" \
        "vaddz.x  $vf28, $vf28, $vf28z\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2     $2, $vi17\n\t" \
        "andi     $2, $2, 0x80\n\t" \
        "bne      $2, $0, 3f\n\t" \
        "lb       $3, 219(%3)\n\t" \
        "lqc2     $vf31, 208(%3)\n\t" \
        "vsubq.x  $vf30, $vf31, Q\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2     $2, $vi17\n\t" \
        "andi     $2, $2, 0x80\n\t" \
        "bne      $3, $0, 1f\n\t" \
        "nop\n\t" \
        "beq      $2, $0, 3f\n\t" \
        "nop\n\t" \
        "j        2f\n\t" \
        "nop\n" \
        "1:\n\t" \
        "bne      $2, $0, 3f\n\t" \
        "nop\n" \
        "2:\n\t" \
        "vaddq.x  $vf31, $vf0, Q\n\t" \
        "sqc2     $vf31, 208(%3)\n\t" \
        "addi     $2, $0, 1\n\t" \
        "sw       $2, 212(%3)\n\t" \
        "vmulax.xyzw ACC, $vf9, $vf8x\n\t" \
        "vmadday.xyzw ACC, $vf10, $vf8y\n\t" \
        "vmaddaz.xyzw ACC, $vf11, $vf8z\n\t" \
        "vmaddw.xyzw $vf31, $vf12, $vf0w\n\t" \
        "sqc2     $vf31, 0(%4)\n" \
        "3:\n\t" \
        ".set reorder" \
        : \
        : "r"(v0), "r"(v1), "r"(v2), "r"(trace_ptr), "r"(hit_out) \
        : "$2", "$3", "memory")

int TRACE_MODEL(MdcHdr *model, const Vector direction, const Vector origin, Vector result, int select_minimum)
{
    Trace *trace = op_spr_alloc(sizeof(Trace));
    Vector *vertices;
    trace->instance = model->entries;
    /* The MDC builder writes a halfword; this routine traverses its low byte. */
    trace->remaining = (u8)model->count;
    trace->hit = 0;
    trace->select_minimum = select_minimum;
    if (select_minimum)
        trace->selected_parameter = 1.0f;
    else
        trace->selected_parameter = -1.0f;
    sceVu0CopyVector(trace->direction, direction);
    trace->direction[3] = 0.0f;
    sceVu0CopyVector(trace->origin, origin);
    trace->origin[3] = 1.0f;

    while (trace->remaining) {
        Submesh *mesh = meshPart(trace->instance);
        trace->mesh = mesh;
        trace->packet = meshGroups(mesh);
        vertices = meshVertices(mesh);
        sceVu0CopyMatrix(trace->mesh_to_world, trace->instance->mat);
        sceVu0InversMatrix(trace->world_to_mesh, trace->mesh_to_world);
        sceVu0ApplyMatrix(trace->local_direction, trace->world_to_mesh, trace->direction);
        sceVu0ApplyMatrix(trace->local_origin, trace->world_to_mesh, trace->origin);
        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                         "lqc2     $vf2, 0(%1)\n"
                         "lqc2     $vf9, 0(%2)\n"
                         "lqc2     $vf10, 16(%2)\n"
                         "lqc2     $vf11, 32(%2)\n"
                         "lqc2     $vf12, 48(%2)"
                         :
                         : "r"(trace->local_direction), "r"(trace->local_origin), "r"(trace->mesh_to_world)
                         : "memory");

        {
            int packet_type = TRIANGLE_PACKET;
            int terminator = END_PACKET;
            do {
                Group *packet = trace->packet;
                Triangle *triangle = (Triangle *)(packet + 1);
                if (packet->kind != packet_type)
                    goto done; /* goto: exit nested loops to cleanup on non-triangle packet */
                trace->triangles = packet->count;
                while (trace->triangles > 0) {
                    Vector *a = vertices + triangle->vertex[0];
                    Vector *b = vertices + triangle->vertex[1];
                    Vector *c = vertices + triangle->vertex[2];
                    TRACE_TEST_TRIANGLE(a, b, c, trace, result);
                    triangle++;
                    trace->triangles--;
                }
                trace->packet = (Group *)triangle;
            } while (trace->packet->kind != terminator);
        }
        trace->remaining--;
        trace->instance++;
    }
done:
    op_spr_free(sizeof(Trace));
    return trace->hit;
}
