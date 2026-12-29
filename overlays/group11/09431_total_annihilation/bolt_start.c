#include "scene.h"
#include "shared/battle/resident_api.h"

void total_annihilation_bolt_start(Bolt *bolt, float size, EgoFloat4 *position, LinkedEffectNode *end, int angle,
                                   int direction, EgoChr *target, int hitAll, EgoTgts *targets)
{
    ego_task_init(&bolt->task, total_annihilation_bolt_task, bolt);
    ego_task_push_back(&g_task_tag, &bolt->task);

    ego_vec_init(&bolt->position, &g_scene_root);
    sceVu0CopyVector(&bolt->position.v, position);
    bolt->position.v.w = 1.0f;
    ego_ivec_init(&bolt->rotation, &g_scene_root);
    bolt->rotation.v.x = 0;
    bolt->rotation.v.y = angle * direction;
    bolt->rotation.v.z = 0;
    ego_vec_init(&bolt->scale, &g_scene_root);
    bolt->scale.v.x = 1.0f;
    bolt->scale.v.y = 1.0f;
    bolt->scale.v.z = 1.0f;
    bolt->scale.v.w = size * 0.7f;
    ego_std_mat_init(&bolt->mat, &g_scene_root, &g_root_mat, &bolt->position, &bolt->rotation, &bolt->scale);
    ego_part_init(&bolt->part, &g_effect_root, &bolt->mat, g_particle_cfg, &g_particle_heap_mgr, 2);
    KeThResHd_Init(&bolt->pool, 1, 32);
    ego_th_cst_init(&bolt->path, &g_effect_root, end, &bolt->position, &bolt->pool, &g_bolt_path_params,
                    (EgoBoneMat *)&bolt->mat);
    bolt->path.pathState.flag |= 0x2C;
    bolt->path.flags |= EGO_TH_START_PATH;
    bolt->targets = targets;
    bolt->hitAll = hitAll;
    bolt->target = target;
    bolt->direction = direction;
    bolt->state = 0;
}
