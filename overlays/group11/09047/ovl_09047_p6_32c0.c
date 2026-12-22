/* Shared P6 -O2 helper: character group node init (hash a3c1ad, 272B). */
#include "p6_character_group.h"
#include "ovl_resident.h"

extern EgoClass D_01B025B0; /* EgoTgts */
extern void func_01B04870(EgoChrSlotArg *);

void func_01B032C0(EgoTgtsInit *arg)
{
    EgoChrSlotArg msg;
    EgoTgts *group = arg->group;
    EgoNode *parent = arg->parent;
    int i;

    group->node.klass = &D_01B025B0;
    group->node.mark = 255;
    group->node.first = group->node.last = &group->node;
    group->node.parent = parent;
    group->node.b1B = 0;
    if (parent != 0) {
        group->node.next = parent;
        group->node.prev = parent->last;
        if (parent->last == parent) {
            parent->first = &group->node;
        } else {
            parent->last->next = &group->node;
        }
        parent->last = &group->node;
        parent->count++;
    }
    /* DEBT(ORDER): Store the context before loading the source ID. */
    *(void * volatile *)&group->context = arg->context;
    group->sourceId = *(volatile int *)&arg->sourceId;
    group->flags = arg->flags;
    /* DEBT(ORDER): Both paths call the same helper. Folding the branch changes scheduling. */
    if (group->flags & 1) {
        group->ids = MsGetTargetList(group->sourceId, &group->count);
    } else {
        group->ids = MsGetTargetList(group->sourceId, &group->count);
    }
    for (i = 0; i < group->count; i++) {
        int id = group->ids[i];
        msg.slot = &group->slots[i];
        msg.parent = arg->parent;
        msg.id = id;
        msg.flags = 0;
        func_01B04870(&msg);
    }
}
