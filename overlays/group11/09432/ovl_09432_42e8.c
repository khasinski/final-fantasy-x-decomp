#include "ego_spark.h"

extern void ego_rise_and_drift_task(EgoTaskCall *);

void ego_rise_and_drift_start(EgoRiseAndDrift *drift, EgoStdMat *transform)
{
    ego_task_init(&drift->task, ego_rise_and_drift_task, drift);
    ego_task_push_back(&g_task_tag, &drift->task);
    drift->transform = transform;
    drift->state = 0;
}
