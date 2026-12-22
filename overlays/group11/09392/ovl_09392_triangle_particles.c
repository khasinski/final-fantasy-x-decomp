#include "common.h"
#include "vu0.h"

#include "../../triangle_particle_mesh.h"

#include "ovl_resident.h"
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
            int index1 = tri->index[1];
            int index2 = tri->index[2];
            int offset0 = index0 * sizeof(Vertex);
            int offset1 = index1 * sizeof(Vertex);
            int offset2 = index2 * sizeof(Vertex);
            int bits;

            vertex = (Vertex *)((u8 *)vertices + offset0);
            {
                float first = vertex->x;
                /* DEBT(FAKE): MIPS_MFC1 explicitly selects the instruction for bits, 3.0f. */
                xyz[0][0] = first;
            }
            xyz[0][1] = vertex->y;
            xyz[0][2] = vertex->z;
            vertex = (Vertex *)((u8 *)vertices + offset1);
            xyz[1][0] = vertex->x;
            xyz[1][1] = vertex->y;
            xyz[1][2] = vertex->z;
            vertex = (Vertex *)((u8 *)vertices + offset2);
            xyz[2][0] = vertex->x;
            xyz[2][1] = vertex->y;
            xyz[2][2] = vertex->z;
            p->center[0] = xyz[0][0] + xyz[1][0] + xyz[2][0];
            p->center[1] = xyz[0][1] + xyz[1][1] + xyz[2][1];
            p->center[2] = xyz[0][2] + xyz[1][2] + xyz[2][2];
            p->center[3] = 1;

            __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                             "qmtc2    %1, $vf2\n"
                             "vdiv     Q, $vf0w, $vf2x\n"
                             "vwaitq\n"
                             "vmulq.xyz $vf1, $vf1, Q\n"
                             "sqc2     $vf1, 0(%0)"
                             :
                             : "r"(p->center), "r"(3.0f)
                             : "memory");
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
