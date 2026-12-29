#include "scene.h"
#include "shared/ego/node/attach.h"
#include "shared/battle/resident_api.h"

extern EgoClass g_ego_tgts_class; /* EgoTgts */
extern u8 *MsGetTargetLinkList(int, int *);
extern void EgoChr_init(EgoChrSlotArg *);

static __inline__ void init_target(EgoChrSlot *slot, EgoNode *parent, int id, u8 flags)
{
    EgoChrSlotArg a;
    a.slot = slot;
    a.parent = parent;
    a.id = id;
    a.flags = flags;
    EgoChr_init(&a);
}

void EgoTgts_init_link_list(HolyTargetsInit *args)
{
    HolyTargets *group = args->group;
    EgoNode *parent = args->parent;
    u8 *primary;
    int i;

    EgoAttachNode(&group->node, parent, &g_ego_tgts_class);
    group->context = args->context;
    {
        int sourceId = args->sourceId;
        group->sourceId = sourceId;
        group->flags = args->flags;
        primary = MsGetTargetList(sourceId, &group->count);
    }
    group->ids = MsGetTargetLinkList(group->sourceId, &group->count);

    for (i = 0; i < group->count; i++) {
        init_target(&group->slots[i], args->parent, group->ids[i], 0);
        if (*primary == group->ids[i]) {
            group->primary = &group->slots[i];
        }
    }
}
