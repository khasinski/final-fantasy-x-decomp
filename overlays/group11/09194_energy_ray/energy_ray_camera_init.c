#include "shared/particle/beam/energy_ray_scene.h"
#include "shared/ego/node/attach.h"
#include "shared/battle/aeon_attack_scene_globals.h"

extern EgoClass g_ego_camera_class; /* EgoCamera */
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void MsBattleSpecialCameraPause(s32);
extern int MsEffectCameraGet(s32, u32, s32);
extern int MsCameraResetMove(int, s32);

void EgoCamera_init(EgoCameraInit *init)
{
    EgoAttachArg attach;
    ComponentTransformInit transform;
    EgoCamera *camera;

    EgoLinkChild(&init->obj->eye.node, init->parent);

    camera = init->obj;
    camera->flags = 0;
    camera->target = 0;

    attach.node = &camera->position.node;
    attach.parent = &camera->eye.node;
    EgoVec_init(&attach);
    camera->position.v.w = 1.0f;
    camera->position.v.x = 0.0f;
    camera->position.v.y = 0.0f;
    camera->position.v.z = 0.0f;

    attach.node = &camera->scale.node;
    attach.parent = &camera->eye.node;
    EgoVec_init(&attach);
    camera->scale.v.x = 1.0f;
    camera->scale.v.y = 1.0f;
    camera->scale.v.z = 1.0f;
    camera->scale.v.w = 1.0f;

    attach.node = &camera->offset.node;
    attach.parent = &camera->eye.node;
    EgoVec_init(&attach);
    camera->offset.v.w = 1.0f;
    camera->offset.v.x = 0.0f;
    camera->offset.v.y = 0.0f;
    camera->offset.v.z = 0.0f;

    attach.node = &camera->rotation.node;
    attach.parent = &camera->eye.node;
    EgoIVec_init(&attach);
    camera->rotation.v.x = 0;
    camera->rotation.v.y = 0;
    camera->rotation.v.z = 0;

    transform.object = (ComponentTransformNode *)&camera->transform;
    transform.parent = camera;
    transform.componentData = &g_root_mat;
    transform.position = &camera->position;
    transform.rotation = &camera->rotation;
    transform.scale = &camera->scale;
    EgoStdMat_init(&transform);

    MsBattleSpecialCameraPause(1);
    camera->id = MsEffectCameraGet(1, 0, 7);
    MsCameraResetMove(camera->id, 0);
    MsCameraResetMove(camera->id, 1);
    init->obj->eye.node.klass = &g_ego_camera_class;
}

void EgoCamera_free(EgoCamera **camera)
{
}
