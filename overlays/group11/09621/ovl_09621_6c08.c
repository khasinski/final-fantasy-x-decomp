#include "jecht_shot.h"

extern EgoTaskTag g_task_tag;

extern void jecht_shot_impact_burst_task(EgoTaskCall *);

/* Energy at `position` under `parent`; the screen is blurred for a moment. */
void jecht_shot_impact_burst_start(ImpactBurst *w, EgoStdMat *parent, EgoVec *position)
{
    ego_task_init(&w->task, jecht_shot_impact_burst_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    ego_vec_init(&w->scale, &g_scene_root);
    w->scale.v.x = 1.0f;
    w->scale.v.y = 1.0f;
    w->scale.v.z = 1.0f;
    w->scale.v.w = 10.5f;
    ego_std_mat_init(&w->frame, &g_scene_root, parent, position, &D_01B00940, &w->scale);
    ego_part_init(&w->glow, &g_effect_root, &w->frame, g_particle_cfg, &g_particle_heap_mgr, 5);
    g_screen_blur.fade.currentColor[3] = 0.0f;
    g_screen_blur.fade.targetColor[3] = 40.0f;
    g_screen_blur.fade.currentScalar = 0.95f;
    g_screen_blur.fade.targetScalar = 0.95f;
    g_screen_blur.position = &g_root_pos;
    g_screen_blur.transform = &w->frame;
    ego_blur_start_fade(&g_screen_blur, 0, 1.0f / 30.0f, 1.0f);
    w->state = 0;
}
