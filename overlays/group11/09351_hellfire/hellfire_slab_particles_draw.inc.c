/* One function shared by containers 09351, 09607: the includer defines SHARED_FN and declares the types and externs. */
#include "shared/draw/vu0_overlay.h"

void SHARED_FN(void)
{
    float mtx[4][4];
    float rotatedCenter[4];
    MESH_SCENE *scene;
    Particle *particle;
    s32 i;
    MeshModelEntry *entry;
    float *displacement;

    MESH_PREPARE();
    scene = MESH_WORK;
#include "model_particles_draw.inc"
}
