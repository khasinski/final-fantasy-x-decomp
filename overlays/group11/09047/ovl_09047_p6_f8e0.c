/* Shared P6 -O2 helper: 64-slot character group node init (hash 00bd78, 272B). */
#include "p6_character_group.h"

extern EgoClass D_01B0EBF0; /* EgoTgts */
extern void func_01B10E90(EgoChrSlotArg *);
extern u8 *MsGetTargetRandomList(int, int *, int);

void EgoTgts64_init_random(EgoTgtsInit64 *arg)
{
    EgoChrSlotArg msg;
    EgoTgts64 *group = arg->group;
    EgoNode *parent = arg->parent;
    int i;

    group->node.klass = &D_01B0EBF0;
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
    group->ids = MsGetTargetRandomList(group->sourceId, &group->count, 1);
    for (i = 0; i < group->count; i++) {
        int id = group->ids[i];
        msg.slot = &group->slots[i];
        msg.parent = arg->parent;
        msg.id = id;
        msg.flags = 0;
        func_01B10E90(&msg);
    }
}
