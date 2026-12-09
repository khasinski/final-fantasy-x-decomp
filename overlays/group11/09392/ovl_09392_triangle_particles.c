#include "common.h"
#include "vu0.h"

typedef struct {
    float center[4], offset[4], angles[4], velocity[4], acceleration[4];
    float spin[4], damping[4];
    int pad70, lifetime, remaining, pad7C;
} Particle;
typedef struct {
    int pad, groups, vertices, padC;
    s16 count;
} Mesh;
typedef struct {
    u8 pad;
    s8 type;
    s16 count;
    u8 rest[12];
} Group;
typedef struct {
    u8 pad[12];
    u16 index[3];
    u8 rest[14];
} Triangle;
typedef struct {
    s16 x, y, z;
} Vertex;
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern int func_002EFD78(void);

void func_01B015A0(Mesh *mesh, Particle *p)
{
    float xyz[4][4];
    int count = mesh->count;
    Group *group = (Group *)((u8 *)mesh + mesh->groups);
    Vertex *vertices = (Vertex *)((u8 *)mesh + mesh->vertices);
    while (count > 0) {
        Triangle *tri = (Triangle *)(group + 1);
        int i;
        if (group->type != 2)
            return;
        for (i = 0; i < group->count; i++, tri++, p++) {
            Vertex *vertex;
            /* DEBT(REG): retain the original EE registers for the packed vertex offsets. */
            int index0 = tri->index[0];
            /* DEBT(REG): Keep index1 in $3 for the value tri->index[1]. */
            register int index1 __asm__("$3") = tri->index[1];
            int index2 = tri->index[2];
            /* DEBT(REG): Keep offset0 in $4 for the assignment to vertex. */
            register int offset0 __asm__("$4") = index0 * sizeof(Vertex);
            /* DEBT(REG): Keep offset1 in $6 for the assignment to vertex. */
            register int offset1 __asm__("$6") = index1 * sizeof(Vertex);
            /* DEBT(REG): Keep offset2 in $3 for the assignment to vertex. */
            register int offset2 __asm__("$3") = index2 * sizeof(Vertex);
            /* DEBT(REG): Keep divisor in $f4 for the MIPS_MFC1 operands. */
            register float divisor __asm__("$f4") = 3.0f;
            int bits;
            /* DEBT(ORDER): Keep divisor live across this point. */
            __asm__("" : "+f"(divisor));

            vertex = (Vertex *)((u8 *)vertices + offset0);
            {
                float first = vertex->x;
                /* DEBT(FAKE): MIPS_MFC1 explicitly selects the instruction for bits, divisor. */
                MIPS_MFC1(bits, divisor);
                xyz[0][0] = first;
            }
            xyz[0][1] = vertex->y;
            xyz[0][2] = vertex->z;
            vertex = (Vertex *)(offset1 + (u32)vertices);
            xyz[1][0] = vertex->x;
            xyz[1][1] = vertex->y;
            xyz[1][2] = vertex->z;
            vertex = (Vertex *)(offset2 + (u32)vertices);
            xyz[2][0] = vertex->x;
            xyz[2][1] = vertex->y;
            xyz[2][2] = vertex->z;
            p->center[0] = xyz[0][0] + xyz[1][0] + xyz[2][0];
            p->center[1] = xyz[0][1] + xyz[1][1] + xyz[2][1];
            p->center[2] = xyz[0][2] + xyz[1][2] + xyz[2][2];
            p->center[3] = 1;

            VU0_LQC2(1, 0, p->center);
            VU0_QMTC2(2, bits);
            VU0_OP("vdiv Q, $vf0w, $vf2x");
            VU0_OP("vwaitq");
            VU0_OP("vmulq.xyz $vf1, $vf1, Q");
            VU0_SQC2(1, 0, p->center);
            p->offset[0] = 0;
            p->offset[1] = 0;
            p->offset[2] = 0;
            p->offset[3] = 1;
            p->velocity[0] = 0;
            p->velocity[1] = -(func_002B3DB0(30.0f) + 40.0f);
            p->velocity[2] = 0;
            p->velocity[3] = 0;
            p->acceleration[0] = 0;
            p->acceleration[1] = p->velocity[1] * -(func_002B3DB0(.0025f) + .005f);
            p->acceleration[2] = 0;
            p->acceleration[3] = 0;
            p->angles[0] = 0;
            p->angles[1] = 0;
            p->angles[2] = 0;
            p->angles[3] = 0;
            p->spin[0] = func_002B3DF8(.04f) + .01f;
            p->spin[1] = func_002B3DF8(.04f) + .01f;
            p->spin[2] = 0;
            p->spin[3] = 0;
            if (!(func_002EFD78() & 1))
                p->spin[0] = -p->spin[0];
            if (!(func_002EFD78() & 1))
                p->spin[1] = -p->spin[1];
            p->damping[0] = p->spin[0] * -(func_002B3DF8(.005f) + .005f);
            p->damping[1] = p->spin[1] * -(func_002B3DF8(.005f) + .005f);
            p->damping[2] = 0;
            p->damping[3] = 0;
            p->lifetime = p->remaining = func_002EFD78() % 11 + 50;
        }
        count -= group->count;
        group = (Group *)tri;
    }
}
