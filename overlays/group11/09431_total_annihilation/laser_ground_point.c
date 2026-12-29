#include "scene.h"
#include "shared/battle/resident_api.h"

extern void (*g_ego_rot_mtx_funcs)(void *, void *);
extern float g_caster_ground_y;                /* height of the ground */

void EgoLzrMv_get_ground_point(EgoLzrMvQuery *query)
{
    EgoFloat4 matrix[4];
    EgoFloat4 point;
    EgoLzrMv *emitter = query->emitter;

    point.y = 10.0f;
    point.x = 5.0f;
    point.w = 1.0f;
    point.z = 0.0f;
    g_ego_rot_mtx_funcs(matrix, &emitter->rotation);
    sceVu0CopyVector(&matrix[3], &emitter->position);
    sceVu0MulMatrix(matrix, ((EgoStdMat *)emitter->source)->worldMatrix, matrix);
    sceVu0ApplyMatrix(query->out, matrix, &point);
    query->out->y = g_caster_ground_y;
}
