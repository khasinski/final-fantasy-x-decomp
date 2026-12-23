#include "total_annihilation.h"
#include "ovl_resident.h"

extern void (*D_01B19C80)(void *, void *);
extern float D_01B00738;                /* height of the ground */

void EgoLzrMv_get_ground_point(EgoLzrMvQuery *query)
{
    EgoFloat4 matrix[4];
    EgoFloat4 point;
    EgoLzrMv *emitter = query->emitter;

    point.y = 10.0f;
    point.x = 5.0f;
    point.w = 1.0f;
    point.z = 0.0f;
    D_01B19C80(matrix, &emitter->rotation);
    sceVu0CopyVector(&matrix[3], &emitter->position);
    sceVu0MulMatrix(matrix, ((EgoStdMat *)emitter->source)->mA0, matrix);
    sceVu0ApplyMatrix(query->out, matrix, &point);
    query->out->y = D_01B00738;
}
