#include "scene.h"
#include "shared/ego/node/node_visit.h"
#include "shared/battle/resident_api.h"

extern int g_update_paused;                  /* paused */
extern float g_caster_ground_y;                /* height of the ground */
extern void (*g_ego_rot_mtx_funcs)(void *, void *);
extern void EgoRing_reserve_full_wrap(PointReservation *);

static __inline__ void update_ring_samples(EgoIter *visit)
{
    EgoFloat4 matrix[4], matrix1[4], matrix2[4];
    EgoFloat4 point, step, scratch0, scratch1;
    EgoInt4 delta;
    EgoIter sourceVisit;
    PointReservation request;

    EgoVisitChildren(visit);

    if (visit->done & 1) {
        int i;
        EgoLzrMv *emitter = (EgoLzrMv *)visit->cur;
        EgoStdMat *source = emitter->source;

        sourceVisit.cur = &source->node;
        sourceVisit.mark = visit->mark;
        EgoStdMat_visit_thunk(&sourceVisit);
        if (emitter->alpha < 0.0f) {
            emitter->alpha = 0.0f;
        }
        if (emitter->active && !g_update_paused && emitter->enabled) {
            request.ring = &emitter->ring;
            request.requested = 4;
            EgoRing_reserve_full_wrap(&request);
            sceVu0ScaleVector(&step, &emitter->velocity, 1.0f / request.requested);
            delta.x = emitter->spin.x / request.requested;
            delta.y = emitter->spin.y / request.requested;
            delta.z = emitter->spin.z / request.requested;
            for (i = 0; i < request.requested; i++) {
                point.y = 15.0f;
                point.x = 5.0f;
                point.w = 1.0f;
                point.z = 0.0f;
                g_ego_rot_mtx_funcs(matrix, &emitter->rotation);
                sceVu0CopyVector(&matrix[3], &emitter->position);
                sceVu0MulMatrix(matrix, ((EgoStdMat *)emitter->source)->worldMatrix, matrix);
                sceVu0ApplyMatrix(&point, matrix, &point);
                point.y = g_caster_ground_y;
                point.w = emitter->alpha;
                sceVu0CopyVector(&request.points[0][i], &point);
                emitter->position.x += step.x;
                emitter->position.y += step.y;
                emitter->position.z += step.z;
                emitter->rotation.x += delta.x;
                emitter->rotation.y += delta.y;
                emitter->rotation.z += delta.z;
            }
        }
    }
}

void EgoLzrMv_visit(EgoIter *visit)
{
    update_ring_samples(visit);
}
