#include "scene.h"
#include "shared/battle/resident_api.h"

void total_annihilation_orb_trail_start(PositionTrail *trail, EgoStdMat *source)
{
    ego_task_init(&trail->task, total_annihilation_orb_trail_task, trail);
    ego_task_push_back(&g_task_tag, &trail->task);

    ego_vec_init(&trail->position, &g_scene_root);
    sceVu0CopyVector(&trail->position.v, &source->worldMatrix[3]);
    ego_vec_init(&trail->scale, &g_scene_root);
    sceVu0CopyVector(&trail->scale.v, &source->scaleNode->v);
    trail->scale.v.w *= 350.0f;
    ego_ivec_init(&trail->rotation, &g_scene_root);
    trail->rotation.v.x = source->rotationNode->v.x + 0x8000;
    trail->rotation.v.y = source->rotationNode->v.y;
    trail->rotation.v.z = source->rotationNode->v.z;
    ego_std_mat_init(&trail->transform, &g_scene_root, &g_root_mat, &trail->position, &trail->rotation, &trail->scale);
    ego_part_init(&trail->part, &g_effect_root, &trail->transform, g_particle_cfg, &g_particle_heap_mgr, 7);
    trail->source = source;
    trail->animation = op_oef2_a_get(g_effect_oef2, 9, 0);
    trail->state = 0;
}
