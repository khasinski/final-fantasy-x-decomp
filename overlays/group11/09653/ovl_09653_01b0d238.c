#define SAMPLE_PARTICLE_POSITION fn_01b0ed30
#include "tracker_update.h"
#include "p6_attach.h"
#include "group_position.h"

extern EgoClass g_ego_grp_pos_class; /* EgoGrpPos */

void EgoThLine_visit(EgoIter *visit)
{
    UpdateParticleTracker(visit);
}

typedef struct {
    EgoNode *parent;
    EgoNode *child;
} AppendChild;

void EgoThLine_append_child(AppendChild *message)
{
    EgoNode *parent = message->parent;
    EgoNode *child = message->child;
    child->next = parent;
    parent->count++;
    child->prev = parent->last;
    parent->last->next = child;
    parent->last = child;
    child->parent = parent;
}

void EgoThLine_detach(ParticleTracker **tracker)
{
    EgoNode *n = &(*tracker)->node;
    EgoNode *p = n->parent;
    if (p != 0) {
        p->count--;
        if (n->next == p) {
            p->last = n->prev;
        } else {
            n->next->prev = n->prev;
        }
        if (n->prev == p) {
            p->first = n->next;
        } else {
            n->prev->next = n->next;
        }
        n->prev = n;
        n->next = n;
        n->parent = 0;
    }
}

void EgoGrpPos_init(GroupPositionInit *init)
{
    EgoLinkChild(&init->object->node, init->parent);
    init->object->group = init->group;
    init->object->node.klass = &g_ego_grp_pos_class;
}

void EgoGrpPos_free(void)
{
}
