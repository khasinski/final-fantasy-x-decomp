#include "externs.h"

/* Task and clocks at the end of Scene in update_ribbon_battle_scene.inc.c. */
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
void EgoTask_init(void *);
void EgoTaskTag_push_back(void *);

void anima_summon_scene_start(AnimaScenePrefix *scene)
{
    union {
        EgoTaskInit init;
        EgoTaskArg queue;
    } m;

    m.init.obj = &scene->task;
    m.init.func = anima_summon_scene_task;
    m.init.context = scene;
    EgoTask_init(&m.init);

    m.queue.task = &g_task_tag;
    m.queue.link = &scene->task.link;
    EgoTaskTag_push_back(&m.queue);

    scene->state = 0;
    scene->elapsed = scene->phaseTime = 0.0f;
}
