#include "scene.h"
#include "shared/battle/resident_api.h"

void total_annihilation_arc_start(LaserArc *arc, EgoLinePos *hit, EgoBoneMat *target)
{
    ego_task_init(&arc->task, total_annihilation_arc_task, arc);
    ego_task_push_back(&g_task_tag, &arc->task);

    ego_th_tgt_init(&arc->end, &g_scene_root, &hit->position, 0);
    arc->end.homingRadius = 100.0f;
    arc->end.homingGain = 1.0f;
    arc->end.arrivalRadius = 5.0f;
    ego_rt_pos2_init(&arc->origin, &g_scene_root, &target->base);
    arc->origin.translation[0] = 0.0f;
    arc->origin.translation[1] = 0.0f;
    arc->origin.translation[2] = 0.0f;
    ego_ivec_init(&arc->rotation, &g_scene_root);
    arc->rotation.v.x = 0;
    arc->rotation.v.y = 0;
    arc->rotation.v.z = 0;
    ego_vec_init(&arc->scale, &g_scene_root);
    arc->scale.v.x = 1.0f;
    arc->scale.v.y = 1.0f;
    arc->scale.v.z = 1.0f;
    arc->scale.v.w = 0.4f;
    ego_std_mat_init(&arc->mat, &g_scene_root, &g_root_mat, &arc->origin.node, &arc->rotation, &arc->scale);
    ego_part_init(&arc->part, &g_effect_root, &arc->mat, g_particle_cfg, &g_particle_heap_mgr, 1);
    KeThResHd_Init(&arc->pool, 2, 128);
    ego_th_cst_init(&arc->path, &g_effect_root, &arc->end, &arc->origin.node, &arc->pool, &g_arc_path_params, target);
    arc->path.paths.flags |= 0x18;
    arc->path.flags |= EGO_TH_START_PATH;
    arc->state = 0;
}
