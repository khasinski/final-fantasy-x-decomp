#include "ego_cam_mat.h"
#include "ego_init.h"
#include "vu0.h"
#include "externs.h"
#include "vu0_overlay.h"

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

void EgoCamMat_init(EgoCamMatInit *a0)
{
    EgoCamMat *s0 = a0->cam;
    EgoIVec *s2 = &s0->rotation;
    EgoVec *s3 = &s0->scale;
    EgoVec *s4 = &s0->position;
    EgoNode *p;

    ego_ivec_init(s2, 0);
    ego_vec_init(s3, 0);
    ego_vec_init(s4, 0);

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
            EgoIVec *rotation = a0->rotation;
            EgoStdMat *parentMat;
            EgoVec *scale;
            a2->base.n0 = position;
            parentMat = a0->parentMat;
            scale = a0->scale;
            a2->base.order = 0;
            a2->base.n2 = scale;
            a2->base.parent = parentMat;
            a2->base.n1 = rotation;
            ego_node_append_child(s0, s2);
        }
    }

    ego_node_append_child(s0, s3);
    ego_node_append_child(s0, s4);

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
    MsBattleSpecialCameraPause(1);
    s0->id = MsCameraGetID(0);

    a0->cam->base.node.klass = &g_ego_cam_mat_class;
}
