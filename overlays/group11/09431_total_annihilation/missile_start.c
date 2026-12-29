#include "scene.h"
#include "shared/battle/resident_api.h"

void total_annihilation_missile_start(Missile *missile, float size, EgoFloat4 *position, EgoIVec *orientation, int angle,
                                      int side, EgoChr *target, EgoStdMat *source, EgoShake *shake)
{
    EgoFloat4 velocity;
    float x;

    ego_task_init(&missile->task, total_annihilation_missile_task, missile);
    ego_task_push_back(&g_task_tag, &missile->task);

    ego_vec_init(&missile->position, &g_scene_root);
    sceVu0CopyVector(&missile->position.v, position);
    ego_add_vec_init(&missile->velocity, &missile->position);
    x = frnd() * 4.0f;
    velocity.x = (x + x) + -12.0f;
    velocity.y = (frnd() - 0.99f) * 1.3f + 0.7f;
    velocity.z = (frnd() - 0.99f) * 5.0f + -2.0f;
    velocity.w = 0.0f;
    sceVu0ApplyMatrix(&missile->velocity.v, source->worldMatrix, &velocity);
    ego_add_vec_init(&missile->acceleration, &missile->velocity);
    missile->acceleration.v.x = 0.0f;
    missile->acceleration.v.y = 0.1f;
    missile->acceleration.v.z = 0.0f;
    ego_mov_mat_init(&missile->movMat, &g_scene_root, &missile->position, &missile->velocity);

    ego_ivec_init(&missile->rotation, &g_scene_root);
    missile->rotation.v.x = 0x8000;
    missile->rotation.v.y = 0;
    missile->rotation.v.z = 0;
    ego_add_ivec_init(&missile->spin, &missile->rotation);
    missile->spin.v.x = -0x400;
    missile->spin.v.y = 0;
    missile->spin.v.z = 0;
    ego_vec_init(&missile->scale, &g_scene_root);
    missile->scale.v.x = 1.0f;
    missile->scale.v.y = 1.0f;
    missile->scale.v.z = 1.0f;
    missile->scale.v.w = 0.00034f;
    ego_std_mat_init(&missile->mat, &g_scene_root, &missile->movMat.base, &g_root_pos, &missile->rotation,
                     &missile->scale);
    ego_omd_init(&missile->mesh, &g_effect_root, &missile->mat, op_oef2_a_get(g_effect_oef2, 4, 0));
    missile->shake = shake;
    missile->target = target;
    missile->side = side;
    missile->state = 0;
}
