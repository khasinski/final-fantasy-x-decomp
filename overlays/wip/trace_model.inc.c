/* Intersect a directed line with the triangles of a transformed model.
 * One local jump compiles as a PC-relative branch to the same instruction. */
#include "vu0.h"

typedef float Vector[4];
typedef Vector Matrix[4];

typedef struct {
    int reserved, packets, vertices;
} Mesh;

typedef struct {
    Mesh *mesh;
    Matrix *matrix;
    u8 reserved[8];
} MeshInstance;

typedef struct {
    u8 pad00[4], count, pad05[11];
    MeshInstance instances[1];
} Model;

typedef struct {
    s8 reserved, type;
    s16 triangles;
    u8 pad04[28];
} Packet;

typedef struct {
    u16 vertices[3];
    u8 other[22];
} Triangle;

typedef struct {
    Matrix inverse, matrix;
    Vector direction, origin, local_direction, local_origin;
    int padC0;
    MeshInstance *instance;
    Packet *packet;
    Mesh *mesh;
    float distance;
    int hit;
    s16 triangles;
    u8 remaining;
    s8 nearest;
    int padDC;
} Trace;

extern Trace *func_002B3888(int);
extern void func_002B39C0(int);
extern void func_002DD0B0(Vector, const Vector);
extern void func_002DD0C0(Matrix, Matrix);
extern void func_002DCF48(Matrix, Matrix);
extern void func_002DCE08(Vector, Matrix, const Vector);

/* Dot product of a vector with the triangle normal, written to its x lane. */
#define DOT_NORMAL(result, vector, sum) do { \
    VU0_OP("vmul.xyz $" result ", $vf6, $" vector); \
    VU0_OP("vaddy.x $" result ", $" result ", $" result "y"); \
    VU0_OP("vaddz.x $" sum ", $" result ", $" result "z"); \
} while (0)

/* The original pipeline waits five VU cycles for the arithmetic flags. */
static __inline__ int negative_x(void)
{
    int flags;
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2(flags, 17);
    return flags & 0x80;
}

/* Signed distance of the intersection from one triangle edge. */
#define EDGE_TEST(edge) do { \
    VU0_OP("vopmula.xyz ACC, $" edge ", $vf28"); \
    VU0_OP("vopmsub.xyz $vf28, $vf28, $" edge); \
    DOT_NORMAL("vf28", "vf28", "vf28"); \
} while (0)

int TRACE_MODEL(Model *model, Vector direction, Vector origin, Vector result, int nearest)
{
    Trace *trace = func_002B3888(sizeof(Trace));
    /* DEBT(REG): Keep out in $22 for the value result. */
    register float *out __asm__("$22") = result;
    Vector *vertices;
    trace->instance = model->instances;
    trace->remaining = model->count;
    trace->hit = 0;
    trace->nearest = nearest;
    if (nearest)
        trace->distance = 1.0f;
    else
        trace->distance = -1.0f;
    func_002DD0B0(trace->direction, direction);
    trace->direction[3] = 0.0f;
    func_002DD0B0(trace->origin, origin);
    trace->origin[3] = 1.0f;

    while (trace->remaining) {
        Mesh *mesh = trace->instance->mesh;
        trace->mesh = mesh;
        trace->packet = (Packet *)((u8 *)mesh + mesh->packets);
        vertices = (Vector *)((u8 *)mesh + mesh->vertices);
        func_002DD0C0(trace->matrix, *trace->instance->matrix);
        func_002DCF48(trace->inverse, trace->matrix);
        func_002DCE08(trace->local_direction, trace->inverse, trace->direction);
        func_002DCE08(trace->local_origin, trace->inverse, trace->origin);
        VU0_LQC2(1, 0, trace->local_direction);
        VU0_LQC2(2, 0, trace->local_origin);
        VU0_LQC2(9, 0, trace->matrix);
        VU0_LQC2(10, 16, trace->matrix);
        VU0_LQC2(11, 32, trace->matrix);
        VU0_LQC2(12, 48, trace->matrix);

        {
            /* DEBT(REG): Keep packet_type in $10 for the test (packet->type != packet_type). */
            register int packet_type __asm__("$10") = 16;
            /* DEBT(REG): Keep terminator in $9 for the value -1. */
            register int terminator __asm__("$9") = -1;
            /* DEBT(ORDER): Keep packet_type, terminator live across this point. */
            __asm__("" : "+r"(packet_type), "+r"(terminator));
            do {
                /* DEBT(REG): Keep left in $4 for the assignment from trace->triangles. */
                register s16 left __asm__("$4");
                Packet *packet = trace->packet;
                /* DEBT(REG): Keep triangle in $8 for the assignment to trace->packet. */
                register Triangle *triangle __asm__("$8") = (Triangle *)(packet + 1);
                if (packet->type != packet_type)
                    goto done;
                trace->triangles = packet->triangles;
                while (trace->triangles > 0) {
                    /* DEBT(REG): Keep a in $7 for the VU0_LQC2 operands. */
                    register Vector *a __asm__("$7") = vertices + triangle->vertices[0];
                    /* DEBT(REG): Keep b in $6 for the VU0_LQC2 operands. */
                    register Vector *b __asm__("$6") = vertices + triangle->vertices[1];
                    /* DEBT(REG): Keep c in $5 for the VU0_LQC2 operands. */
                    register Vector *c __asm__("$5") = vertices + triangle->vertices[2];
                    int sign, mode;
                    VU0_LQC2(3, 0, a);
                    VU0_LQC2(4, 0, b);
                    VU0_LQC2(5, 0, c);
                    VU0_OP("vsub.xyz $vf31, $vf4, $vf3");
                    VU0_OP("vsub.xyz $vf30, $vf5, $vf4");
                    VU0_OP("vopmula.xyz ACC, $vf31, $vf30");
                    VU0_OP("vopmsub.xyz $vf6, $vf30, $vf31");
                    DOT_NORMAL("vf29", "vf1", "vf29");
                    DOT_NORMAL("vf28", "vf3", "vf7");
                    DOT_NORMAL("vf28", "vf2", "vf28");
                    VU0_OP("vsub.x $vf28, $vf28, $vf7");
                    VU0_OP("vdiv Q, $vf28x, $vf29x");
                    VU0_OP("vsub.xyz $vf29, $vf3, $vf5");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vmulq.xyz $vf28, $vf1, Q");
                    VU0_OP("vsub.xyz $vf8, $vf2, $vf28");

                    VU0_OP("vsub.xyz $vf28, $vf8, $vf4");
                    EDGE_TEST("vf31");
                    sign = negative_x();
                    VU0_OP("vsub.xyz $vf28, $vf8, $vf5");
                    if (sign)
                        goto next;
                    EDGE_TEST("vf30");
                    sign = negative_x();
                    VU0_OP("vsub.xyz $vf28, $vf8, $vf3");
                    if (sign)
                        goto next;
                    EDGE_TEST("vf29");
                    sign = negative_x();
                    mode = trace->nearest;
                    if (sign)
                        goto next;
                    VU0_LQC2(31, 208, trace);
                    VU0_OP("vsubq.x $vf30, $vf31, Q");
                    sign = negative_x();
                    /* DEBT(ORDER): Keep sign live across this point. */
                    __asm__("" : "+r"(sign));
                    if (mode == 0) {
                        if (!sign)
                            goto next;
                    } else if (sign) {
                        goto next;
                    }
                    VU0_OP("vaddq.x $vf31, $vf0, Q");
                    VU0_SQC2(31, 208, trace);
                    /* DEBT(FAKE): MIPS_ADDI0 explicitly selects the instruction for sign, 1. */
                    MIPS_ADDI0(sign, 1);
                    trace->hit = sign;
                    VU0_OP("vmulax.xyzw ACC, $vf9, $vf8x");
                    VU0_OP("vmadday.xyzw ACC, $vf10, $vf8y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf11, $vf8z");
                    VU0_OP("vmaddw.xyzw $vf31, $vf12, $vf0w");
                    VU0_SQC2(31, 0, out);
next:
                    /* DEBT(ORDER): Prevent memory operations from moving across this point. */
                    __asm__ volatile("" ::: "memory");
                    triangle++;
                    left = trace->triangles;
                    /* DEBT(ORDER): Keep left live across this point. */
                    __asm__("" : "+r"(left));
                    trace->triangles = --left;
                }
                trace->packet = (Packet *)triangle;
            } while (trace->packet->type != terminator);
        }
        trace->remaining--;
        trace->instance++;
    }
done:
    func_002B39C0(sizeof(Trace));
    return trace->hit;
}
