#include "total_annihilation.h"
#include "ovl_resident.h"

void total_annihilation_arc_start(LaserArc *arc, EgoLinePos *hit, EgoBoneMat *target)
{
    ego_task_init(&arc->task, total_annihilation_arc_task, arc);
    ego_task_push_back(&D_01B00AF0, &arc->task);

    ego_th_tgt_init(&arc->end, &D_01B00B08, &hit->position, 0);
    arc->end.f30 = 100.0f;
    arc->end.f34 = 1.0f;
    arc->end.f38 = 5.0f;
    ego_rt_pos2_init(&arc->origin, &D_01B00B08, &target->base);
    arc->origin.translation[0] = 0.0f;
    arc->origin.translation[1] = 0.0f;
    arc->origin.translation[2] = 0.0f;
    ego_ivec_init(&arc->rotation, &D_01B00B08);
    arc->rotation.v.x = 0;
    arc->rotation.v.y = 0;
    arc->rotation.v.z = 0;
    ego_vec_init(&arc->scale, &D_01B00B08);
    arc->scale.v.x = 1.0f;
    arc->scale.v.y = 1.0f;
    arc->scale.v.z = 1.0f;
    arc->scale.v.w = 0.4f;
    ego_std_mat_init(&arc->mat, &D_01B00B08, &D_01B008E0, &arc->origin.node, &arc->rotation, &arc->scale);
    ego_part_init(&arc->part, &D_01B00B28, &arc->mat, D_01B2E0D4, &D_01B2E0A8, 1);
    KeThResHd_Init(&arc->pool, 2, 128);
    ego_th_cst_init(&arc->path, &D_01B00B28, &arc->end, &arc->origin.node, &arc->pool, &D_01B006C0, target);
    arc->path.pathState.flag |= 0x18;
    arc->path.flag54 |= 1;
    arc->state = 0;
}
