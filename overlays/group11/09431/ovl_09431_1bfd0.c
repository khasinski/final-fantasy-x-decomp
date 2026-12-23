#include "total_annihilation.h"
#include "ovl_resident.h"

void total_annihilation_missile_start(Missile *missile, float size, EgoFloat4 *position, EgoIVec *orientation, int angle,
                                      int side, EgoChr *target, EgoStdMat *source, EgoShake *shake)
{
    EgoFloat4 velocity;
    float x;

    ego_task_init(&missile->task, total_annihilation_missile_task, missile);
    ego_task_push_back(&D_01B00AF0, &missile->task);

    ego_vec_init(&missile->position, &D_01B00B08);
    sceVu0CopyVector(&missile->position.v, position);
    ego_add_vec_init(&missile->velocity, &missile->position);
    x = frnd() * 4.0f;
    velocity.x = (x + x) + -12.0f;
    velocity.y = (frnd() - 0.99f) * 1.3f + 0.7f;
    velocity.z = (frnd() - 0.99f) * 5.0f + -2.0f;
    velocity.w = 0.0f;
    sceVu0ApplyMatrix(&missile->velocity.v, source->mA0, &velocity);
    ego_add_vec_init(&missile->acceleration, &missile->velocity);
    missile->acceleration.v.x = 0.0f;
    missile->acceleration.v.y = 0.1f;
    missile->acceleration.v.z = 0.0f;
    ego_mov_mat_init(&missile->movMat, &D_01B00B08, &missile->position, &missile->velocity);

    ego_ivec_init(&missile->rotation, &D_01B00B08);
    missile->rotation.v.x = 0x8000;
    missile->rotation.v.y = 0;
    missile->rotation.v.z = 0;
    ego_add_ivec_init(&missile->spin, &missile->rotation);
    missile->spin.v.x = -0x400;
    missile->spin.v.y = 0;
    missile->spin.v.z = 0;
    ego_vec_init(&missile->scale, &D_01B00B08);
    missile->scale.v.x = 1.0f;
    missile->scale.v.y = 1.0f;
    missile->scale.v.z = 1.0f;
    missile->scale.v.w = 0.00034f;
    ego_std_mat_init(&missile->mat, &D_01B00B08, &missile->movMat.base, &D_01B00850, &missile->rotation,
                     &missile->scale);
    ego_omd_init(&missile->mesh, &D_01B00B28, &missile->mat, op_oef2_a_get(D_01B00640, 4, 0));
    missile->shake = shake;
    missile->target = target;
    missile->side = side;
    missile->state = 0;
}
