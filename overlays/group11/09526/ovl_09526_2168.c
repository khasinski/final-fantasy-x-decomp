#include "jecht_beam.h"

extern EgoTaskTag g_task_tag;
extern void jecht_beam_motion_task(EgoTaskCall *);

void jecht_beam_motion_start(BeamMotion *motion, EgoChr *caster)
{
    ego_task_init(&motion->task, jecht_beam_motion_task, motion);
    ego_task_push_back(&g_task_tag, &motion->task);
    motion->caster = caster;
    motion->frames = 0;
    motion->state = 0;
}
