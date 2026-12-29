#include "thors_hammer_short_scene_work.h"

/* A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void thors_hammer_short_arcs_step(EgoTaskCall *call, ShortArcs *arcs, LinkedEffectNode *firstTarget, LinkedEffectNode *lastTarget,
                                                ParticleNode *arc, ParticleNode *thinArcs, ParticleTracker *tracker)
{
    switch (arcs->state) {
    case 0:
        firstTarget->f30 = 30.0f;
        firstTarget->f34 = 1.0f;
        firstTarget->f38 = 5.0f;
        lastTarget->f30 = 30.0f;
        lastTarget->f34 = 1.0f;
        lastTarget->f38 = 20.0f;
        arc->pathState.flag |= 0x18;
        thinArcs->pathState.flag |= 0x10;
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
    LinkedEffectNode *firstTarget = arcs->firstTarget;
    LinkedEffectNode *lastTarget = arcs->lastTarget;
    ParticleNode *arc = arcs->arc;
    ParticleNode *thinArcs = arcs->thinArcs;
    ParticleTracker *tracker = arcs->tracker;

    thors_hammer_short_arcs_step(call, arcs, firstTarget, lastTarget, arc, thinArcs, tracker);
}

void thors_hammer_short_arcs_start(ShortArcs *arcs, ParticleNode *arc, ParticleNode *thinArcs, LinkedEffectNode *firstTarget,
                                   LinkedEffectNode *lastTarget, ParticleTracker *tracker)
{
    ego_task_init(&arcs->task, thors_hammer_short_arcs_task, arcs);
    ego_task_push_back(&g_task_tag, &arcs->task);

    firstTarget->f38 = 5.0f;
    firstTarget->f30 = 30.0f;
    firstTarget->f34 = 1.0f;
    lastTarget->f30 = 30.0f;
    lastTarget->f34 = 1.0f;
    lastTarget->f38 = 20.0f;
    arc->pathState.flag |= 0x18;
    thinArcs->pathState.flag |= 0x10;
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
