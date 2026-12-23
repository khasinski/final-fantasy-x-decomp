#include "total_annihilation.h"
#include "ovl_resident.h"

void total_annihilation_laser_start(Laser *laser, EgoStdMat *source, EgoBoneMat *target)
{
    int signs;

    ego_task_init(&laser->task, total_annihilation_laser_task, laser);
    ego_task_push_back(&D_01B00AF0, &laser->task);

    ego_lzr_mv_init(&laser->emitter, &D_01B00B08, laser->points, 64, sizeof(EgoFloat4), source);
    signs = MsRnd();
    laser->emitter.spin.x = (1 - (signs & 2)) * ((MsRnd() & 0x1000) + 0x1800);
    laser->emitter.spin.y = (1 - ((signs >> 1) & 2)) * ((MsRnd() & 0x1000) + 0x1800);
    laser->emitter.spin.z = 0;
    ego_lzr_init(&laser->beam, &D_01B00B28, &laser->emitter, op_oef2_a_get(D_01B00640, 9, 1));
    ego_line_pos_init(&laser->hit, &D_01B00B08, &laser->emitter);
    ego_vec_init(&laser->scale, &D_01B00B08);
    laser->scale.v.x = 1.0f;
    laser->scale.v.y = 1.0f;
    laser->scale.v.z = 1.0f;
    laser->scale.v.w = 0.5f;
    ego_std_mat_init(&laser->mat, &D_01B00B08, &D_01B008E0, &laser->hit.position, &D_01B008B0, &laser->scale);
    total_annihilation_arc_start(&laser->arc, &laser->hit, target);
    laser->state = 0;
}
