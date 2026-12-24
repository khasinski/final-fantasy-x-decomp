#ifndef OVL_09577_BATTLE_EFFECT_INIT_H
#define OVL_09577_BATTLE_EFFECT_INIT_H

#include "ego_cam_mat.h"
#include "vu0.h"
#include "vu0_overlay.h"

extern EgoClass g_ego_cam_mat_class; /* EgoCamMat */
extern void EgoNode_append_child(void *);
extern void MsBattleSpecialCameraPause(int);
extern int MsEffectCameraGet(int, int, int);
extern void MsCameraResetMove(int, int);

typedef EgoCamMatInit ArgB708; /* the name that 09196 uses */

static __inline__ void init_battle_effect(EgoCamMatInit *init, int prepare)
{
    void *m[2];
    EgoCamMat *cam = init->cam;
    EgoIVec *camRotation = &cam->rotation;
    EgoVec *camScale = &cam->scale;
    EgoVec *camPosition = &cam->position;
    EgoNode *parent;

    m[0] = camRotation;
    m[1] = 0;
    EgoIVec_init(m);

    m[0] = camScale;
    m[1] = 0;
    EgoVec_init(m);

    m[0] = camPosition;
    m[1] = 0;
    EgoVec_init(m);

    {
        EgoCamMat *mat = init->cam;
        parent = init->parent;
        init->position = &mat->position;
        init->rotation = &mat->rotation;
        init->scale = &mat->scale;
        mat->base.node.mark = 0xFF;
        mat->base.node.last = &mat->base.node;
        mat->base.node.first = &mat->base.node;
        mat->base.node.parent = parent;
        mat->base.node.b1B = 0;
        if (parent != 0) {
            mat->base.node.next = parent;
            mat->base.node.prev = parent->last;
            if (parent->last == parent) {
                parent->first = &mat->base.node;
            } else {
                parent->last->next = &mat->base.node;
            }
            parent->last = &mat->base.node;
            parent->count++;
        }

        {
            EgoVec *position = init->position;
            void **message = m;
            EgoIVec *rotation = init->rotation;
            EgoStdMat *parentMat;
            EgoVec *scale;
            mat->base.n0 = position;
            parentMat = init->parentMat;
            /* DEBT(ORDER): Keep parentMat, message live across this point. */
            __asm__("" : "+r"(message));
            scale = init->scale;
            mat->base.order = 0;
            /* DEBT(ORDER): Keep rotation, scale, parentMat live across this point with mat->base.order available. */
            __asm__("" :  : "m"(mat->base.order));
            mat->base.n1 = rotation;
            mat->base.n2 = scale;
            /* DEBT(ORDER): Keep parentMat live across this point with mat->base.n2 available. */
            __asm__("");
            mat->base.u120.p.parent = parentMat;
            m[0] = cam;
            m[1] = camRotation;
            EgoNode_append_child(message);
        }
    }

    m[0] = cam;
    m[1] = camScale;
    EgoNode_append_child(m);

    m[0] = cam;
    m[1] = camPosition;
    EgoNode_append_child(m);

    OVL_STORE_UNIT_W_ONE(&cam->rotation.v, &cam->scale.v, &cam->position.v);

    cam->flags = 0;
    {
        EgoStdMat *target = init->target;
        EgoVec *targetOffset = init->targetOffset;
        cam->target = target;
        cam->targetOffset = targetOffset;
    }
    {
        EgoStdMat *eye = init->eye;
        EgoVec *eyeOffset = init->eyeOffset;
        cam->eye = eye;
        cam->eyeOffset = eyeOffset;
    }
    if (prepare) {
        MsBattleSpecialCameraPause(1);
    }
    cam->id = MsEffectCameraGet(1, 0, 7);
    MsCameraResetMove(cam->id, 0);
    MsCameraResetMove(cam->id, 1);

    init->cam->base.node.klass = &g_ego_cam_mat_class;
}

#endif
