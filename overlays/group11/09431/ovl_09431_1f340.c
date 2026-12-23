#include "total_annihilation.h"
#include "p6_visit.h"
#include "ovl_resident.h"

extern int D_01B00040;                  /* paused */
extern float D_01B00738;                /* height of the ground */
extern void (*D_01B19C80)(void *, void *);
extern void func_01B28D48(EgoIter *);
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
        func_01B28D48(&sourceVisit);
        if (emitter->alpha < 0.0f) {
            emitter->alpha = 0.0f;
        }
        if (emitter->active && !D_01B00040 && emitter->enabled) {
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
                D_01B19C80(matrix, &emitter->rotation);
                sceVu0CopyVector(&matrix[3], &emitter->position);
                sceVu0MulMatrix(matrix, ((EgoStdMat *)emitter->source)->mA0, matrix);
                sceVu0ApplyMatrix(&point, matrix, &point);
                point.y = D_01B00738;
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
