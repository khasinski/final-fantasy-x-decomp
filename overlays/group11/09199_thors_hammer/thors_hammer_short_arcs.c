#include "thors_hammer_short_scene_work.h"

/* A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void thors_hammer_short_arcs_step(EgoTaskCall *call, ShortArcs *arcs, EgoThTgt *firstTarget, EgoThTgt *lastTarget,
                                                EgoThCst *arc, EgoThCst *thinArcs, ParticleTracker *tracker)
{
    switch (arcs->state) {
    case 0:
        firstTarget->homingRadius = 30.0f;
        firstTarget->homingGain = 1.0f;
        firstTarget->arrivalRadius = 5.0f;
        lastTarget->homingRadius = 30.0f;
        lastTarget->homingGain = 1.0f;
        lastTarget->arrivalRadius = 20.0f;
        arc->paths.flags |= 0x18;
        thinArcs->paths.flags |= 0x10;
        arcs->state++;
        break;
    case 10:
        thinArcs->flags |= EGO_TH_START_PATH;
        arcs->state++;
        break;
    case 11:
        arcs->state = 12;
        break;
    case 12:
        arcs->state = 13;
        arcs->stateFrames = 0;
        break;
    case 13:
        if (arcs->stateFrames >= 5) {
            arcs->state = 20;
            thors_hammer_short_arcs_step(call, arcs, firstTarget, lastTarget, arc, thinArcs, tracker);
            return;
        }
        break;
    case 20:
        arcs->state = 21;
        break;
    case 30:
        arcs->state = 31;
    case 31:
        tracker->sampleTime += 4.0f;
        break;
    case 10000:
        ego_task_unlink(call->task);
        break;
    }

    arcs->stateFrames++;
    arcs->totalFrames++;
}

void thors_hammer_short_arcs_task(EgoTaskCall *call)
{
    ShortArcs *arcs = call->context;
    EgoThTgt *firstTarget = arcs->firstTarget;
    EgoThTgt *lastTarget = arcs->lastTarget;
    EgoThCst *arc = arcs->arc;
    EgoThCst *thinArcs = arcs->thinArcs;
    ParticleTracker *tracker = arcs->tracker;

    thors_hammer_short_arcs_step(call, arcs, firstTarget, lastTarget, arc, thinArcs, tracker);
}

void thors_hammer_short_arcs_start(ShortArcs *arcs, EgoThCst *arc, EgoThCst *thinArcs, EgoThTgt *firstTarget,
                                   EgoThTgt *lastTarget, ParticleTracker *tracker)
{
    ego_task_init(&arcs->task, thors_hammer_short_arcs_task, arcs);
    ego_task_push_back(&g_task_tag, &arcs->task);

    firstTarget->arrivalRadius = 5.0f;
    firstTarget->homingRadius = 30.0f;
    firstTarget->homingGain = 1.0f;
    lastTarget->homingRadius = 30.0f;
    lastTarget->homingGain = 1.0f;
    lastTarget->arrivalRadius = 20.0f;
    arc->paths.flags |= 0x18;
    thinArcs->paths.flags |= 0x10;
    arc->flags |= EGO_TH_START_PATH;
    thinArcs->flags |= EGO_TH_START_PATH;

    arcs->firstTarget = firstTarget;
    arcs->lastTarget = lastTarget;
    arcs->arc = arc;
    arcs->thinArcs = thinArcs;
    arcs->tracker = tracker;
    arcs->totalFrames = 0;
    arcs->state = 0;
}
