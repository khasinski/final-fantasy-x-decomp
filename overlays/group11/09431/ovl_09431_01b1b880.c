#include "total_annihilation.h"
#include "ovl_resident.h"

void total_annihilation_orb_trail_start(PositionTrail *trail, EgoStdMat *source)
{
    ego_task_init(&trail->task, total_annihilation_orb_trail_task, trail);
    ego_task_push_back(&D_01B00AF0, &trail->task);

    ego_vec_init(&trail->position, &D_01B00B08);
    sceVu0CopyVector(&trail->position.v, &source->mA0[3]);
    ego_vec_init(&trail->scale, &D_01B00B08);
    sceVu0CopyVector(&trail->scale.v, &source->n2->v);
    trail->scale.v.w *= 350.0f;
    ego_ivec_init(&trail->rotation, &D_01B00B08);
    trail->rotation.v.x = source->n1->v.x + 0x8000;
    trail->rotation.v.y = source->n1->v.y;
    trail->rotation.v.z = source->n1->v.z;
    ego_std_mat_init(&trail->transform, &D_01B00B08, &D_01B008E0, &trail->position, &trail->rotation, &trail->scale);
    ego_part_init(&trail->part, &D_01B00B28, &trail->transform, D_01B2E0D4, &D_01B2E0A8, 7);
    trail->source = source;
    trail->animation = op_oef2_a_get(D_01B00640, 9, 0);
    trail->state = 0;
}
