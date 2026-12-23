#include "total_annihilation.h"
#include "ovl_resident.h"

void total_annihilation_bolt_start(Bolt *bolt, float size, EgoFloat4 *position, LinkedEffectNode *end, int angle,
                                   int direction, EgoChr *target, int hitAll, LaserTargets *targets)
{
    ego_task_init(&bolt->task, total_annihilation_bolt_task, bolt);
    ego_task_push_back(&D_01B00AF0, &bolt->task);

    ego_vec_init(&bolt->position, &D_01B00B08);
    sceVu0CopyVector(&bolt->position.v, position);
    bolt->position.v.w = 1.0f;
    ego_ivec_init(&bolt->rotation, &D_01B00B08);
    bolt->rotation.v.x = 0;
    bolt->rotation.v.y = angle * direction;
    bolt->rotation.v.z = 0;
    ego_vec_init(&bolt->scale, &D_01B00B08);
    bolt->scale.v.x = 1.0f;
    bolt->scale.v.y = 1.0f;
    bolt->scale.v.z = 1.0f;
    bolt->scale.v.w = size * 0.7f;
    ego_std_mat_init(&bolt->mat, &D_01B00B08, &D_01B008E0, &bolt->position, &bolt->rotation, &bolt->scale);
    ego_part_init(&bolt->part, &D_01B00B28, &bolt->mat, D_01B2E0D4, &D_01B2E0A8, 2);
    KeThResHd_Init(&bolt->pool, 1, 32);
    ego_th_cst_init(&bolt->path, &D_01B00B28, end, &bolt->position, &bolt->pool, &D_01B00650,
                    (EgoBoneMat *)&bolt->mat);
    bolt->path.pathState.flag |= 0x2C;
    bolt->path.flag54 |= 1;
    bolt->targets = targets;
    bolt->hitAll = hitAll;
    bolt->target = target;
    bolt->direction = direction;
    bolt->state = 0;
}
