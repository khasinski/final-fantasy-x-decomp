/* Shared P6 -O2 helper: 64-slot character group node init (hash 00bd78, 272B). */
#include "shared/ego/character/character_group.h"

extern EgoClass g_ego_tgts_class; /* EgoTgts */
extern void EgoChr_init(EgoChrSlotArg *);
extern u8 *MsGetTargetRandomList(int, int *, int);

void EgoTgts64_init_random(EgoTgtsInit64 *arg)
{
    EgoChrSlotArg msg;
    EgoTgts64 *group = arg->group;
    EgoNode *parent = arg->parent;
    int i;

    group->node.klass = &g_ego_tgts_class;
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
    group->context = arg->context;
    group->sourceId = arg->sourceId;
    group->flags = arg->flags;
    group->ids = MsGetTargetRandomList(group->sourceId, &group->count, 1);
    for (i = 0; i < group->count; i++) {
        int id = group->ids[i];
        msg.slot = &group->slots[i];
        msg.parent = arg->parent;
        msg.id = id;
        msg.flags = 0;
        EgoChr_init(&msg);
    }
}
