/* Shared P6 -O2 helper: 64-slot character group node init (hash 00bd78, 272B). */
#include "character_group.h"

extern EgoClass g_ego_tgts_class; /* EgoTgts */
extern void EgoChr_init(EgoChrSlotArg *);
extern u8 *MsGetTargetRandomList(int, int *, int);

void EgoTgts64_init_random(EgoTgtsInit64 *init)
{
    EgoChrSlotArg msg;
    EgoTgts64 *group = init->group;
    EgoNode *parent = init->parent;
    int i;

    group->node.klass = &g_ego_tgts_class;
    group->node.mark = 255;
    group->node.first = group->node.last = &group->node;
    group->node.parent = parent;
    group->node.pausable = 0;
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
    group->context = init->context;
    group->sourceId = init->sourceId;
    group->flags = init->flags;
    group->ids = MsGetTargetRandomList(group->sourceId, &group->count, 1);
    for (i = 0; i < group->count; i++) {
        int id = group->ids[i];
        msg.slot = &group->slots[i];
        msg.parent = init->parent;
        msg.id = id;
        msg.flags = 0;
        EgoChr_init(&msg);
    }
}
