/* Intersect a directed line with the triangles of a transformed model. */
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/particle/trail/trail_trace.h"

extern TrailModelTrace TRACE_MODEL;

typedef TrailVector Vector;
typedef Vector Matrix[4];

#include "shared/draw/mesh/textured_mesh_geometry.h"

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
        OVL_LOAD_RAY(trace->local_direction, trace->local_origin, trace->mesh_to_world);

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
                    OVL_TRACE_TRIANGLE(a, b, c, trace, result);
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
