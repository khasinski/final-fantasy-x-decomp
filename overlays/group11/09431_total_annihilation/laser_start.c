#include "scene.h"
#include "shared/battle/resident_api.h"

void total_annihilation_laser_start(Laser *laser, EgoStdMat *source, EgoBoneMat *target)
{
    int signs;

    ego_task_init(&laser->task, total_annihilation_laser_task, laser);
    ego_task_push_back(&g_task_tag, &laser->task);

    ego_lzr_mv_init(&laser->emitter, &g_scene_root, laser->points, 64, sizeof(EgoFloat4), source);
    signs = MsRnd();
    laser->emitter.spin.x = (1 - (signs & 2)) * ((MsRnd() & 0x1000) + 0x1800);
    laser->emitter.spin.y = (1 - ((signs >> 1) & 2)) * ((MsRnd() & 0x1000) + 0x1800);
    laser->emitter.spin.z = 0;
    ego_lzr_init(&laser->beam, &g_effect_root, &laser->emitter, op_oef2_a_get(g_effect_oef2, 9, 1));
    ego_line_pos_init(&laser->hit, &g_scene_root, &laser->emitter);
    ego_vec_init(&laser->scale, &g_scene_root);
    laser->scale.v.x = 1.0f;
    laser->scale.v.y = 1.0f;
    laser->scale.v.z = 1.0f;
    laser->scale.v.w = 0.5f;
    ego_std_mat_init(&laser->mat, &g_scene_root, &g_root_mat, &laser->hit.position, &g_root_rot, &laser->scale);
    total_annihilation_arc_start(&laser->arc, &laser->hit, target);
    laser->state = 0;
}
