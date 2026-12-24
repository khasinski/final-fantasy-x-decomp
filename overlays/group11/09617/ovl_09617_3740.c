#include "triumphant_grasp.h"
#include "ovl_resident.h"
#include "externs.h"

extern void triumphant_grasp_grab_task(EgoTaskCall *);
extern void EgoMovMat_init_scaled(void *);

static __inline__ void call_EgoMovMat_init_scaled(GraspMovingMatrix *obj, EgoNode *ringParent, EgoStdMat *parent,
                                                  EgoIVec *rotation, EgoVec *scale, EgoChr *character) {
    struct {
        GraspMovingMatrix *obj;
        EgoNode *ringParent;
        EgoStdMat *parent;
        EgoIVec *rotation;
        EgoVec *scale;
        EgoChr *character;
    } m;
    m.obj = obj;
    m.ringParent = ringParent;
    m.parent = parent;
    m.rotation = rotation;
    m.scale = scale;
    m.character = character;
    EgoMovMat_init_scaled(&m);
}

void triumphant_grasp_grab_start(GraspGrab *o, EgoChr *target, EgoChr *caster, EgoBoneMat *hand) {
    EgoFloat4 matrix[4];
    EgoFloat4 offset;

    ego_task_init(&o->task, triumphant_grasp_grab_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    ego_vec_init(&o->targetScale, &g_scene_root);
    ego_chr_get_scale(target, &o->targetScale.v);
    ego_ivec_init(&o->rotation, &g_scene_root);
    ego_chr_get_yaw16(target, &o->rotation.v);
    call_EgoMovMat_init_scaled(&o->matrix, &g_scene_root, &g_root_mat, &o->rotation, &o->targetScale, target);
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
