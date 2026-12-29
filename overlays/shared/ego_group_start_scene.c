/* 09047 starts a group effect by enqueuing its embedded EgoTask. */
#include "ego_character_group.h"
#include "ego_init.h"
#include "ego_scene_globals.h"

extern void ego_group_effect_task(EgoTaskCall *);

void ego_group_effect_start(EgoGroupEffect *eff)
{
    ego_task_init(&eff->task, ego_group_effect_task, eff);
    ego_task_push_back(&g_task_tag, &eff->task);

    eff->state = 0;
    eff->elapsed = eff->elapsed20 = 0.0f;
}
