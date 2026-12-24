#include "script.h"
#include "ego_init.h"

extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;

void aerospark_orbit_streams_start(OrbitWork *work, const float *end, const float *start)
{
    union {
        EgoTaskInit init;
        EgoTaskArg enqueue;
        OrbitInitCommand orbit;
    } args;

    args.init.obj = &work->task;
    args.init.func = aerospark_orbit_streams_task;
    args.init.context = work;
    EgoTask_init(&args.init);

    args.enqueue.task = &g_task_tag;
    args.enqueue.link = &work->task.link;
    EgoTaskTag_push_back(&args.enqueue);

    args.orbit.node = &g_orbit_circle;
    args.orbit.parent = &g_scene_root;
    args.orbit.end = end;
    args.orbit.start = start;
    EgoCirLine_init(&args.orbit);

    work->frames = 0;
    work->state = 0;
}
