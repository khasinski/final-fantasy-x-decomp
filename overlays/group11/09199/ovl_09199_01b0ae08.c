#include "scene.h"
#include "ego_init.h"

extern EgoTaskTag g_task_tag;

void thors_hammer_arcs_task(EgoTaskCall *a0)
{
    IxionArcs *s0 = a0->context;
    LinkedEffectNode *a3 = s0->first;
    LinkedEffectNode *t1 = s0->second;
    ParticleNode *t0 = s0->mainArc;
    ParticleNode *a2 = s0->extraArcs;
    ParticleTracker *t2 = s0->tracker;

top:
    switch (s0->state) {
    case 0:
        a3->f30 = 30.0f;
        a3->f34 = 1.0f;
        a3->f38 = 5.0f;
        t1->f30 = 30.0f;
        t1->f34 = 1.0f;
        t1->f38 = 20.0f;
        t0->pathState.flag |= 0x18;
        a2->pathState.flag |= 0x10;
        s0->state++;
        break;
    case 10:
        t0->flag54 |= 1;
        s0->state++;
        break;
    case 11:
        a2->flag54 |= 1;
        s0->state++;
        break;
    case 12:
        a2->flag54 |= 1;
        s0->timer = 0;
        s0->state++;
        break;
    case 13:
        if (s0->timer >= 5) {
            s0->state = 20;
            goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 20:
        s0->state = 21;
        break;
    case 30:
        s0->state = 31;
    case 31:
        t2->sampleTime += 4.0f;
        break;
    case 10000:
        ego_task_unlink(a0->task);
        break;
    }

    s0->timer++;
    s0->frames++;
}

void thors_hammer_arcs_start(IxionArcs *a0, ParticleNode *a1, ParticleNode *a2, LinkedEffectNode *a3, LinkedEffectNode *t0, ParticleTracker *t1)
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
