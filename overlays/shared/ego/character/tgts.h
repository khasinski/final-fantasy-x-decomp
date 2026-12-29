#ifndef FFX_EGO_TGTS_H
#define FFX_EGO_TGTS_H

#include "shared/ego/task_and_control_init.h"

/* All targets of a command, each with its own character block. */
typedef struct EgoTgts {
    EgoNode node;
    u8 pad1C[4];
    EgoChr chrs[8];             /* 0x020 */
    int count;                  /* 0x520 */
    u8 pad524[0x1C];
} EgoTgts;

extern void EgoTgts_init(void *);
extern void EgoTgts_free(void *);
extern void EgoTgts_detach(void *);

static __inline__ void ego_tgts_init(EgoTgts *targets, EgoNode *parent, int sourceId, void *context, u8 flags)
{
    struct { EgoTgts *targets; EgoNode *parent; int sourceId; void *context; u8 flags; } m;
    m.targets = targets;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

static __inline__ void ego_tgts_free(EgoTgts *targets)
{
    EgoTgts *m = targets;
    EgoTgts_free(&m);
}

static __inline__ void ego_tgts_detach(EgoTgts *targets)
{
    EgoTgts *m = targets;
    EgoTgts_detach(&m);
}

#endif
