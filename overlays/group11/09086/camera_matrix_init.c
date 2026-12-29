#include "shared/ego/math/cam_mat.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/attach.h"
#include "vu0.h"
#include "scene_globals.h"
#include "shared/draw/vu0_overlay.h"

extern EgoClass g_ego_cam_mat_class; /* EgoCamMat */
extern void EgoNode_append_child(void *);
extern void MsBattleSpecialCameraPause(int);
extern int MsCameraGetID(int);

static __inline__ void ego_node_append_child(void *parent, void *child)
{
    struct { void *parent; void *child; } m;
    m.parent = parent;
    m.child = child;
    EgoNode_append_child(&m);
}

void EgoCamMat_init(EgoCamMatInit *args)
{
    EgoCamMat *cam = args->cam;
    EgoIVec *camRotation = &cam->rotation;
    EgoVec *camScale = &cam->scale;
    EgoVec *camPosition = &cam->position;
    EgoNode *parentNode;

    ego_ivec_init(camRotation, 0);
    ego_vec_init(camScale, 0);
    ego_vec_init(camPosition, 0);

    {
        EgoCamMat *node = args->cam;
        parentNode = args->parent;
        args->position = &node->position;
        args->rotation = &node->rotation;
        args->scale = &node->scale;
        EgoLinkChild(&node->base.node, parentNode);

        {
            EgoVec *position = args->position;
            EgoIVec *rotation = args->rotation;
            EgoStdMat *parentMat;
            EgoVec *scale;
            node->base.positionNode = position;
            parentMat = args->parentMat;
            scale = args->scale;
            node->base.order = 0;
            node->base.scaleNode = scale;
            node->base.parent = parentMat;
            node->base.rotationNode = rotation;
            ego_node_append_child(cam, camRotation);
        }
    }

    ego_node_append_child(cam, camScale);
    ego_node_append_child(cam, camPosition);

    OVL_STORE_UNIT_W_ONE(&cam->rotation.v, &cam->scale.v, &cam->position.v);

    cam->flags = 0;
    {
        EgoStdMat *target = args->target;
        EgoVec *targetOffset = args->targetOffset;
        cam->target = target;
        cam->targetOffset = targetOffset;
    }
    {
        EgoStdMat *eye = args->eye;
        EgoVec *eyeOffset = args->eyeOffset;
        cam->eye = eye;
        cam->eyeOffset = eyeOffset;
    }
    MsBattleSpecialCameraPause(1);
    cam->id = MsCameraGetID(0);

    args->cam->base.node.klass = &g_ego_cam_mat_class;
}
