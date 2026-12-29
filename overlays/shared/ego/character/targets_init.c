/* Shared P6 -O2 helper: character group node init (hash a3c1ad, 272B). */
#include "character_group.h"
#include "shared/battle/resident_api.h"

extern EgoClass g_ego_tgts_class; /* EgoTgts */
#ifdef FFX_EFFECT_JP_060
#include "target_types.h"
typedef EgoEarlyChrArg CharacterArg;
typedef EgoEarlyTgtsInit GroupInit;
typedef EgoEarlyTgts Group;
#else
typedef EgoChrSlotArg CharacterArg;
typedef EgoTgtsInit GroupInit;
typedef EgoTgts Group;
#endif
extern void EgoChr_init(CharacterArg *);

void EgoTgts_init(GroupInit *init)
{
    CharacterArg msg;
    Group *group = init->group;
    EgoNode *parent = init->parent;
    int i;

    group->node.klass = &g_ego_tgts_class;
    group->node.mark = 255;
    group->node.first = group->node.last = &group->node;
    group->node.parent = parent;
#ifndef FFX_EFFECT_JP_060
    group->node.pausable = 0;
#endif
    if (parent != 0) {
        group->node.next = parent;
        group->node.prev = parent->last;
#ifdef FFX_EFFECT_JP_060
        parent->last->next = &group->node;
#else
        if (parent->last == parent) {
            parent->first = &group->node;
        } else {
            parent->last->next = &group->node;
        }
#endif
        parent->last = &group->node;
        parent->count++;
    }
    group->context = init->context;
    group->sourceId = init->sourceId;
    group->flags = init->flags;
    /* DEBT(ORDER): Both paths call the same helper. Folding the branch changes scheduling. */
    if (group->flags & 1) {
        group->ids = MsGetTargetList(group->sourceId, &group->count);
    } else {
        group->ids = MsGetTargetList(group->sourceId, &group->count);
    }
    for (i = 0; i < group->count; i++) {
        int id = group->ids[i];
        msg.slot = &group->slots[i];
        msg.parent = init->parent;
        msg.id = id;
        msg.flags = 0;
        EgoChr_init(&msg);
    }
}
