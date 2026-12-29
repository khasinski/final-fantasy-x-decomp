#include "shared/particle/beam/energy_ray_scene.h"
#include "shared/ego/node/attach.h"
#include "shared/battle/aeon_attack_scene_globals.h"

extern EgoClass g_ego_camera_class; /* EgoCamera */
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void MsBattleSpecialCameraPause(s32);
extern int MsEffectCameraGet(s32, u32, s32);
extern int MsCameraResetMove(int, s32);

void EgoCamera_init(EgoCameraInit *a0)
{
    EgoAttachArg m0;
    ComponentTransformInit m1;
    EgoCamera *s0;

    EgoLinkChild(&a0->obj->eye.node, a0->parent);

    s0 = a0->obj;
    s0->flags = 0;
    s0->target = 0;

    m0.node = &s0->position.node;
    m0.parent = &s0->eye.node;
    EgoVec_init(&m0);
    s0->position.v.w = 1.0f;
    s0->position.v.x = 0.0f;
    s0->position.v.y = 0.0f;
    s0->position.v.z = 0.0f;

    m0.node = &s0->scale.node;
    m0.parent = &s0->eye.node;
    EgoVec_init(&m0);
    s0->scale.v.x = 1.0f;
    s0->scale.v.y = 1.0f;
    s0->scale.v.z = 1.0f;
    s0->scale.v.w = 1.0f;

    m0.node = &s0->offset.node;
    m0.parent = &s0->eye.node;
    EgoVec_init(&m0);
    s0->offset.v.w = 1.0f;
    s0->offset.v.x = 0.0f;
    s0->offset.v.y = 0.0f;
    s0->offset.v.z = 0.0f;

    m0.node = &s0->rotation.node;
    m0.parent = &s0->eye.node;
    EgoIVec_init(&m0);
    s0->rotation.v.x = 0;
    s0->rotation.v.y = 0;
    s0->rotation.v.z = 0;

    m1.object = &s0->frame;
    m1.parent = s0;
    m1.componentData = g_sym_0830;
    m1.position = &s0->position;
    m1.rotation = &s0->rotation;
    m1.scale = &s0->scale;
    EgoStdMat_init(&m1);

    MsBattleSpecialCameraPause(1);
    s0->id = MsEffectCameraGet(1, 0, 7);
    MsCameraResetMove(s0->id, 0);
    MsCameraResetMove(s0->id, 1);
    a0->obj->eye.node.klass = &g_ego_camera_class;
}

void EgoCamera_free(EgoCamera **camera)
{
}
