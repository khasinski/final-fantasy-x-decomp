#include "orbit.h"
#include "shared/ego/task_and_control_init.h"

extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;

void aerospark_orbit_streams_start(OrbitWork *work, const float *end, const float *start)
{
    ego_task_init(&work->task, aerospark_orbit_streams_task, work);
    ego_task_push_back(&g_task_tag, &work->task);

    {
        OrbitInitCommand orbit;
        orbit.node = &g_orbit_circle;
        orbit.parent = &g_scene_root;
        orbit.end = end;
        orbit.start = start;
        EgoCirLine_init(&orbit);
    }

    work->frames = 0;
    work->state = 0;
}
