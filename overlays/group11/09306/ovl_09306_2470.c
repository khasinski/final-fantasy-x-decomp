#include "p6_character_group.h"
#include "ego_init.h"

typedef struct {
    EgoTask task;
    int state;
} Effect_09306;

extern int D_01B005A4;
extern EgoTaskTag D_01B00970;
extern EgoNode D_01B00988;
extern EgoTgts D_01B009D0;
extern void ego_swallow_pull_task(EgoTaskCall *);
extern void EgoTgts_init(EgoTgtsInit *);

static __inline__ void init_targets(EgoTgts *group, EgoNode *parent, int sourceId, int context, u8 flags)
{
    EgoTgtsInit m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

void ego_swallow_pull_start(Effect_09306 *effect)
{
    ego_task_init(&effect->task, ego_swallow_pull_task, effect);
    ego_task_push_back(&D_01B00970, &effect->task);
    init_targets(&D_01B009D0, &D_01B00988, D_01B005A4, 0, 1);
    effect->state = 0;
}
