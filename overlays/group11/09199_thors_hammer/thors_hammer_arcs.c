#include "shared/ego/camera/camera_scene.h"
#include "shared/ego/task_and_control_init.h"

extern EgoTaskTag g_task_tag;

static __inline__ void thors_hammer_arcs_step(EgoTaskCall *call, IxionArcs *arcs)
{
    EgoThTgt *first = arcs->first;
    EgoThTgt *second = arcs->second;
    EgoThCst *mainArc = arcs->mainArc;
    EgoThCst *extraArcs = arcs->extraArcs;
    ParticleTracker *tracker = arcs->tracker;

    switch (arcs->state) {
    case 0:
        first->homingRadius = 30.0f;
        first->homingGain = 1.0f;
        first->arrivalRadius = 5.0f;
        second->homingRadius = 30.0f;
        second->homingGain = 1.0f;
        second->arrivalRadius = 20.0f;
        mainArc->paths.flags |= 0x18;
        extraArcs->paths.flags |= 0x10;
        arcs->state++;
        break;
    case 10:
        mainArc->flags |= EGO_TH_START_PATH;
        arcs->state++;
        break;
    case 11:
        extraArcs->flags |= EGO_TH_START_PATH;
        arcs->state++;
        break;
    case 12:
        extraArcs->flags |= EGO_TH_START_PATH;
        arcs->timer = 0;
        arcs->state++;
        break;
    case 13:
        if (arcs->timer >= 5) {
            arcs->state = 20;
            thors_hammer_arcs_step(call, arcs);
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

    arcs->timer++;
    arcs->frames++;
}

void thors_hammer_arcs_task(EgoTaskCall *call)
{
    IxionArcs *arcs = call->context;
    thors_hammer_arcs_step(call, arcs);
}

void thors_hammer_arcs_start(IxionArcs *a0, EgoThCst *a1, EgoThCst *a2, EgoThTgt *a3, EgoThTgt *t0, ParticleTracker *t1)
{
    ego_task_init(&a0->task, thors_hammer_arcs_task, a0);
    ego_task_push_back(&g_task_tag, &a0->task);

    a0->first = a3;
    a0->second = t0;
    a0->mainArc = a1;
    a0->extraArcs = a2;
    a0->tracker = t1;
    a0->frames = 0;
    a0->state = 0;
}
