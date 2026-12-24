#include "ego_cam_mat.h"
#include "vu0.h"
#include "externs.h"
#include "vu0_overlay.h"

extern EgoClass g_ego_cam_mat_class; /* EgoCamMat */
extern void EgoNode_append_child(void *);
extern void MsBattleSpecialCameraPause(int);
extern int MsCameraGetID(int);

void EgoCamMat_init(EgoCamMatInit *a0)
{
    void *m[2];
    EgoCamMat *s0 = a0->cam;
    void *s2 = &s0->rotation;
    void *s3 = &s0->scale;
    void *s4 = &s0->position;
    EgoNode *p;

    m[0] = s2;
    m[1] = 0;
    func_01B11310(m);

    m[0] = s3;
    m[1] = 0;
    func_01B0F5A0(m);

    m[0] = s4;
    m[1] = 0;
    func_01B0F5A0(m);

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
            void *p0C = a0->position;
            void **mp = m;
            void *p10 = a0->rotation;
            void *p08;
            void *p14;
            a2->base.n0 = p0C;
            p08 = a0->parentMat;
            p14 = a0->scale;
            a2->base.order = 0;
            __asm__ volatile("" : "+r"(mp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a2->base.n2 = p14;
            a2->base.u120.p.parent = p08;
            a2->base.n1 = p10;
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
    MsBattleSpecialCameraPause(1);
    s0->id = MsCameraGetID(0);

    a0->cam->base.node.klass = &g_ego_cam_mat_class;
}
