#include "grasp_work.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern void triumphant_grasp_grab_task(EgoTaskCall *);

void triumphant_grasp_grab_start(GraspGrab *o, EgoChr *target, EgoChr *caster, EgoBoneMat *hand) {
    EgoFloat4 matrix[4];
    EgoFloat4 offset;

    ego_task_init(&o->task, triumphant_grasp_grab_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    ego_vec_init(&o->targetScale, &g_scene_root);
    ego_chr_get_scale(target, &o->targetScale.v);
    ego_ivec_init(&o->rotation, &g_scene_root);
    ego_chr_get_yaw16(target, &o->rotation.v);
    ego_mov_mat_init_scaled(&o->matrix, &g_scene_root, &g_root_mat, &o->rotation, &o->targetScale, target);
    o->matrix.base.order = 1;

    ego_chr_get_root_mtx(caster, matrix);
    offset.x = 500.0f;
    offset.y = -2000.0f;
    offset.z = -16200.001f;
    offset.w = 1.0f;
    sceVu0ApplyMatrix(&o->matrix.position, matrix, &offset);
    o->matrix.position.y += 25.0f;
    ego_chr_set_org_mtx(target, &o->matrix.base);

    o->hand = hand;
    o->caster = caster;
    o->target = target;
    o->w28 = 0;
    o->frame = 0;
    o->state = 0;
}
