#include "anima_summon_scene_globals.h"
#include "shared/ego/task_and_control_init.h"

/* Task and clocks at the end of Scene in ribbon_battle_scene_update.inc.c. */
typedef struct {
    u8 objects[0x2A00];
    EgoTask task;
    u32 state;
    float elapsed;
    float phaseTime;
} AnimaScenePrefix;

#if defined(__R5900__)
typedef char AnimaScenePrefixLayout[
    offsetof(AnimaScenePrefix, task) == 0x2A00 &&
    offsetof(AnimaScenePrefix, state) == 0x2A18 &&
    offsetof(AnimaScenePrefix, phaseTime) == 0x2A20 ? 1 : -1];
#endif

void anima_summon_scene_task(EgoTaskCall *);

void anima_summon_scene_start(AnimaScenePrefix *scene)
{
    ego_task_init(&scene->task, anima_summon_scene_task, scene);
    ego_task_push_back(&g_task_tag, &scene->task);

    scene->state = 0;
    scene->elapsed = scene->phaseTime = 0.0f;
}
