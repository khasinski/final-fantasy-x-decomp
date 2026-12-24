#include "triumphant_grasp.h"
#include "externs.h"

extern void triumphant_grasp_caster_motion_task(EgoTaskCall *);
extern int MsGetMotionNum(s32);

void triumphant_grasp_caster_motion_start(GraspCasterMotion *o, EgoChr *caster) {
    EgoFloat4 unused; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

    ego_task_init(&o->task, triumphant_grasp_caster_motion_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    ego_vec_init(&o->position, &g_scene_root);
    ego_chr_get_pos(caster, &o->position.v);
    o->ground = o->position.v.y;
    o->position.v.w = 1.0f;
    o->position.v.y += 25.0f;
    ego_ivec_init(&o->rotation, &g_scene_root);
    ego_chr_get_yaw16(caster, &o->rotation.v);
    ego_vec_init(&o->scale, &g_scene_root);
    ego_chr_get_scale(caster, &o->scale.v);
    ego_std_mat_init(&o->transform, &g_scene_root, &g_root_mat, &o->position, &o->rotation, &o->scale);
    ego_chr_set_org_mtx(caster, &o->transform);

    if (MsGetMotionNum(caster->id) == 201) {
        o->motionSet = 0;
    } else {
        o->motionSet = 1;
    }
    o->caster = caster;
    o->frame = 0;
    o->state = 0;
}
