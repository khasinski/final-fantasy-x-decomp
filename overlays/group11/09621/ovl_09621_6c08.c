#include "jecht_shot.h"

extern EgoTaskTag D_01B00B80;

extern void jecht_shot_impact_burst_task(EgoTaskCall *);

/* Energy at `position` under `parent`; the screen is blurred for a moment. */
void jecht_shot_impact_burst_start(ImpactBurst *w, EgoStdMat *parent, EgoVec *position)
{
    ego_task_init(&w->task, jecht_shot_impact_burst_task, w);
    ego_task_push_back(&D_01B00B80, &w->task);
    ego_vec_init(&w->scale, &D_01B00BB0);
    w->scale.v.x = 1.0f;
    w->scale.v.y = 1.0f;
    w->scale.v.z = 1.0f;
    w->scale.v.w = 10.5f;
    ego_std_mat_init(&w->frame, &D_01B00BB0, parent, position, &D_01B00940, &w->scale);
    ego_part_init(&w->glow, &D_01B00BF0, &w->frame, D_01B17EB4, &D_01B17E88, 5);
    D_01B00C60.fade.currentColor[3] = 0.0f;
    D_01B00C60.fade.targetColor[3] = 40.0f;
    D_01B00C60.fade.currentScalar = 0.95f;
    D_01B00C60.fade.targetScalar = 0.95f;
    D_01B00C60.position = &D_01B008E0;
    D_01B00C60.transform = &w->frame;
    ego_blur_start_fade(&D_01B00C60, 0, 1.0f / 30.0f, 1.0f);
    w->state = 0;
}
