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

static __inline__ void init_battle_effect(EgoCamMatInit *a0, int prepare)
{
    void *m[2];
    EgoCamMat *s0 = a0->cam;
    EgoIVec *s2 = &s0->rotation;
    EgoVec *s3 = &s0->scale;
    EgoVec *s4 = &s0->position;
    EgoNode *p;

    m[0] = s2;
    m[1] = 0;
    EgoIVec_init(m);

    m[0] = s3;
    m[1] = 0;
    EgoVec_init(m);

    m[0] = s4;
    m[1] = 0;
    EgoVec_init(m);

    {
        EgoCamMat *a2 = a0->cam;
        p = a0->parent;
        a0->position = &a2->position;
        a0->rotation = &a2->rotation;
        a0->scale = &a2->scale;
        a2->base.node.mark = 0xFF;
        a2->base.node.last = &a2->base.node;
        a2->base.node.first = &a2->base.node;
        a2->base.node.parent = p;
        a2->base.node.b1B = 0;
        if (p != 0) {
            a2->base.node.next = p;
            a2->base.node.prev = p->last;
            if (p->last == p) {
                p->first = &a2->base.node;
            } else {
                p->last->next = &a2->base.node;
            }
            p->last = &a2->base.node;
            p->count++;
        }

        {
            EgoVec *position = a0->position;
            void **mp = m;
            EgoIVec *rotation = a0->rotation;
            EgoStdMat *parentMat;
            EgoVec *scale;
            a2->base.n0 = position;
            parentMat = a0->parentMat;
            /* DEBT(ORDER): Keep parentMat, mp live across this point. */
            __asm__("" : "+r"(mp));
            scale = a0->scale;
            a2->base.order = 0;
            /* DEBT(ORDER): Keep rotation, scale, parentMat live across this point with a2->base.order available. */
            __asm__("" :  : "m"(a2->base.order));
            a2->base.n1 = rotation;
            a2->base.n2 = scale;
            /* DEBT(ORDER): Keep parentMat live across this point with a2->base.n2 available. */
            __asm__("");
            a2->base.u120.p.parent = parentMat;
            m[0] = s0;
            m[1] = s2;
            EgoNode_append_child(mp);
        }
    }

    m[0] = s0;
    m[1] = s3;
    EgoNode_append_child(m);

    m[0] = s0;
    m[1] = s4;
    EgoNode_append_child(m);

    OVL_STORE_UNIT_W_ONE(&s0->rotation.v, &s0->scale.v, &s0->position.v);

    s0->flags = 0;
    {
        EgoStdMat *target = a0->target;
        EgoVec *targetOffset = a0->targetOffset;
        s0->target = target;
        s0->targetOffset = targetOffset;
    }
    {
        EgoStdMat *eye = a0->eye;
        EgoVec *eyeOffset = a0->eyeOffset;
        s0->eye = eye;
        s0->eyeOffset = eyeOffset;
    }
    if (prepare) {
        MsBattleSpecialCameraPause(1);
    }
    s0->id = MsEffectCameraGet(1, 0, 7);
    MsCameraResetMove(s0->id, 0);
    MsCameraResetMove(s0->id, 1);

    a0->cam->base.node.klass = &g_ego_cam_mat_class;
}

#endif
