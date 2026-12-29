#include "shared/ego/character/character_group.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/api.h"

typedef struct {
    EgoTask task;
    int state;
} Effect_09306;

extern int g_effect_id;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoTgts g_target_group;
extern void ego_swallow_pull_task(EgoTaskCall *);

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
    ego_task_push_back(&g_task_tag, &effect->task);
    init_targets(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
    effect->state = 0;
}
