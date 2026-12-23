#include "total_annihilation.h"

void total_annihilation_bolt_volley_start(BoltVolley *w, EgoChr *caster, LaserTargets *targets, EgoVec *position)
{
    int i;

    ego_task_init(&w->task, total_annihilation_bolt_volley_task, w);
    ego_task_push_back(&D_01B00AF0, &w->task);

    ego_ivec_init(&w->rotation, &D_01B00B08);
    ego_chr_get_yaw16(caster, &w->rotation.v);
    ego_std_mat_init(&w->mat, &D_01B00B08, &D_01B008E0, position, &w->rotation, &D_01B00880);
    for (i = 0; i < 2; i++) {
        ego_vec_init(&w->sidePos[i], &D_01B00B08);
        w->sidePos[i].v.x = D_01B006A8[i];
        w->sidePos[i].v.y = -33.0f;
        w->sidePos[i].v.z = 0.0f;
        w->sidePos[i].v.w = 1.0f;
        ego_ivec_init(&w->sideRot[i], &D_01B00B08);
        w->sideRot[i].v.x = -0x700;
        w->sideRot[i].v.y = 0;
        w->sideRot[i].v.z = D_01B006B0[i];
        ego_vec_init(&w->sideScale[i], &D_01B00B08);
        w->sideScale[i].v.x = 1.0f;
        w->sideScale[i].v.y = 1.0f;
        w->sideScale[i].v.z = 1.0f;
        w->sideScale[i].v.w = 0.22f;
        ego_std_mat_init(&w->sideMat[i], &D_01B00B08, &w->mat, &w->sidePos[i], &w->sideRot[i], &w->sideScale[i]);
        ego_part_init(&w->sidePart[i], &D_01B00B28, &w->sideMat[i], D_01B2E0D4, &D_01B2E0A8, 4);
    }
    for (i = 0; i < 8; i++) {
        w->bolts[i].state = 0x2000;
    }
    w->targets = targets;
    w->caster = caster;
    w->wait = 20;
    w->sequence = 0;
    w->state = 0;
}
