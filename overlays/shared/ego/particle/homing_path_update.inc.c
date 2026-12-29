#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/node_visit.h"
#include "shared/ego/particle/th_cst.h"

extern void (*OVL_9190_ROT_FN)(void *, void *);
extern u8 OVL_9190_DATA0[];
extern u8 OVL_9190_DATA1[];
extern void KeThCp_Update(ThCpUpdate *);
extern void KeThCp_Draw(void *paths, void *matrix, void *scale, void *timing, void *packet, unsigned long alpha,
                        unsigned long test, void *color);

static __inline__ EgoFloat4 *apply_matrix_inplace(EgoFloat4 *v, EgoFloat4 *mtx)
{
    sceVu0ApplyMatrix(v, mtx, v);
    return v;
}

/* EgoThCst_visit of the older class: the direction comes from the angles of a rotation node. */
void OVL_9190_FUNC(EgoIter *visit)
{
    EgoFloat4 rotation[4];
    EgoFloat4 direction = { OVL_9190_DIR_INIT };
    ThCpUpdate step;
    float scale[2] = { 1.0f, 13.0f / 12.0f };
    EgoNode *node = visit->cur;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        EgoNode *child = node->last;
        while (child != node) {
            visit->cur = child;
            child = child->prev;
            visit->cur->klass->methods[EGO_NODE_VISIT].visit(visit);
        }
        visit->cur = node;
        node->mark = visit->mark;
        visit->done = 1;
    }

    if (visit->done & 1) {
        ParticleNode *emitter = (ParticleNode *)visit->cur;
        EgoIter originVisit;
        EgoIter rotationVisit;
        EgoIter targetVisit;
        EgoThCstAddBp start;

        originVisit.cur = emitter->origin;
        originVisit.mark = visit->mark;
        originVisit.cur->klass->methods[EGO_NODE_VISIT].visit(&originVisit);

        rotationVisit.cur = emitter->transform;
        rotationVisit.mark = visit->mark;
        rotationVisit.cur->klass->methods[EGO_NODE_VISIT].visit(&rotationVisit);

        targetVisit.cur = emitter->target;
        targetVisit.mark = visit->mark;
        targetVisit.cur->klass->methods[EGO_NODE_VISIT].visit(&targetVisit);

#define OVL_9190_DO_ROT() \
        OVL_9190_ROT_FN(rotation, &((EgoIVec *)emitter->transform)->v); \
        apply_matrix_inplace(&direction, rotation);

#ifndef OVL_9190_ROT_AFTER_HELPER
        OVL_9190_DO_ROT();
#endif

        if (emitter->flags & EGO_TH_START_PATH) {
            EgoThCstAddBp *message = &start;
            EgoVec *origin;
            EgoFloat4 *position;
            origin = emitter->origin;
            start.node = emitter;
            position = &origin->v;
            {
                EgoThCstAddBp *argument = message;
                start.position = position;
                message->direction = &direction;
                OVL_9190_HELPER(argument);
            }
            emitter->flags &= ~EGO_TH_START_PATH;
        }

#ifdef OVL_9190_ROT_AFTER_HELPER
        OVL_9190_DO_ROT();
#endif

        {
            EgoFloat4 *target = &((EgoVec *)emitter->target)->v; /* EgoThTgt has its position at the same place */
            EgoFloat4 *position = &((EgoVec *)emitter->origin)->v;
            void *pool = emitter->pool;
            struct ParticlePathTiming *timing = emitter->timing;
            step.target = target;
            step.pool = pool;
            step.timing = timing;
            step.position = position;
            step.direction = &direction;
            step.paths = &emitter->pathState;
        }
        KeThCp_Update(&step);

        KeThCp_Draw(&emitter->pathState, OVL_9190_DATA0, scale, emitter->timing, OVL_9190_DATA1, 0x48, 0x51801UL,
                    &emitter->tintR);
    }
}
