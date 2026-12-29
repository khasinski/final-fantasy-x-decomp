#ifndef OVL_09577_BATTLE_EFFECT_INIT_H
#define OVL_09577_BATTLE_EFFECT_INIT_H

#include "shared/ego/math/cam_mat.h"
#include "shared/ego/node/attach.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern EgoClass g_ego_cam_mat_class; /* EgoCamMat */
extern void EgoNode_append_child(void *);
extern void MsBattleSpecialCameraPause(int);
extern int MsEffectCameraGet(int, int, int);
extern void MsCameraResetMove(int, int);

typedef EgoCamMatInit ArgB708; /* the name that 09196 uses */

static __inline__ void append_child(EgoNode *parent, EgoNode *child)
{
    struct { EgoNode *parent, *child; } m;
    m.parent = parent;
    m.child = child;
    EgoNode_append_child(&m);
}

/* The base matrix of the camera, with the three nodes that the object owns. */
static __inline__ void init_cam_mat_base(EgoCamMatInit *init)
{
    EgoCamMat *cam = init->cam;

    init->position = &cam->position;
    init->rotation = &cam->rotation;
    init->scale = &cam->scale;

    EgoLinkChild(&cam->base.node, init->parent);
    cam->base.positionNode = init->position;
    cam->base.rotationNode = init->rotation;
    cam->base.scaleNode = init->scale;
    cam->base.parent = init->parentMat;
    cam->base.order = 0;
}

/* The constructor of 09196. 09577 has the same with a pause of the battle camera and writes it out: with `prepare` 1 the
 * folded test takes a place in the compiler's schedule and two registers change. */
static __inline__ void init_battle_effect(EgoCamMatInit *init, int prepare)
{
    EgoCamMat *cam = init->cam;

    ego_ivec_init(&cam->rotation, 0);
    ego_vec_init(&cam->scale, 0);
    ego_vec_init(&cam->position, 0);
    init_cam_mat_base(init);
    append_child(&cam->base.node, &cam->rotation.node);
    append_child(&cam->base.node, &cam->scale.node);
    append_child(&cam->base.node, &cam->position.node);
    OVL_STORE_UNIT_W_ONE(&cam->rotation.v, &cam->scale.v, &cam->position.v);

    cam->flags = 0;
    cam->target = init->target;
    cam->targetOffset = init->targetOffset;
    cam->eye = init->eye;
    cam->eyeOffset = init->eyeOffset;
    if (prepare) {
        MsBattleSpecialCameraPause(1);
    }
    cam->id = MsEffectCameraGet(1, 0, 7);
    MsCameraResetMove(cam->id, 0);
    MsCameraResetMove(cam->id, 1);

    init->cam->base.node.klass = &g_ego_cam_mat_class;
}

#endif
