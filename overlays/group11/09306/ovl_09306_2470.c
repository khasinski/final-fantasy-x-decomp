#include "p6_character_group.h"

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
extern void EgoTask_init(EgoTaskInit *);
extern void EgoTaskTag_push_back(EgoTaskArg *);

static __inline__ void init_task(EgoTask *obj, void (*func)(EgoTaskCall *), void *context)
{
    EgoTaskInit m;
    m.obj = obj;
    m.func = func;
    m.context = context;
    EgoTask_init(&m);
}

static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link)
{
    EgoTaskArg m;
    m.task = tag;
    m.link = link;
    EgoTaskTag_push_back(&m);
}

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
    init_task(&effect->task, ego_swallow_pull_task, effect);
    push_task(&D_01B00970, &effect->task.link);
    init_targets(&D_01B009D0, &D_01B00988, D_01B005A4, 0, 1);
    effect->state = 0;
}
