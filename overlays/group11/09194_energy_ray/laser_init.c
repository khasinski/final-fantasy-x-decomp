#include "shared/particle/trail/trail_effect.h"

typedef struct {
    TrailEffect *obj;
    EgoNode *parent;
    void *root;
    TrailAttachment *trail;
    void *tip;
    ShapeAnimation *sprite;
    TrailModel *model;
    u32 projected;
} EgoLzrInit;

extern EgoClass g_ego_lzr_class; /* EgoLzr */
extern void EgoLzr_draw_graded_strip(void *arg0, void *arg1);
extern void EgoLzr_draw_strip(void *arg0, void *arg1);

void EgoLzr_init(EgoLzrInit *a0) {
    TrailEffect *n = a0->obj;
    EgoNode *p = a0->parent;
    EgoNode *node = &n->node;

    node->mark = 0xFF;
    node->last = node;
    node->first = node;
    node->parent = p;
    node->pausable = 0;
    if (p != 0) {
        node->next = p;
        node->prev = p->last;
        if (p->last == p) {
            p->first = node;
        } else {
            p->last->next = node;
        }
        p->last = node;
        p->count++;
    }

    {
        void *root = a0->root;
        OpTimedHandler fn0 = EgoLzr_draw_graded_strip;
        TrailAttachment *ring = a0->trail;
        void *a1;
        ShapeAnimation *t0;
        void *a2;
        void *tip;
        s32 a3;
        n->root = root;
        a1 = n;
        a2 = 0;
        t0 = a0->sprite;
        a3 = 0;
        tip = a0->tip;
        n->cursor = 0;
        n->cooldown = 0;
        {
            float f0 = 1.0f;
            TrailModel *model;
            model = a0->model;
            n->trail = ring;
            n->tip = tip;
            n->sprite = t0;
            n->stripOpacity = f0;
            n->gapOpacity = f0;
            n->model = model;
        }
        n->gradedCallbackId = op_func_after_ot3d_set(fn0, a1, a2, a3);
    }
    n->stripCallbackId = op_func_after_ot3d_set(EgoLzr_draw_strip, n, 0, 0);
    if ((n->projected = a0->projected) != 0) {
        n->center = 0x008080F0;
        n->edge = 0x00202020;
    } else {
        n->center = 0x28;
        n->edge = 0x32;
    }
    a0->obj->node.klass = &g_ego_lzr_class;
}
