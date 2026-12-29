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
extern void EgoLzr_draw_graded_strip(void *effect, void *unused);
extern void EgoLzr_draw_strip(void *effect, void *unused);

void EgoLzr_init(EgoLzrInit *args) {
    TrailEffect *laser = args->obj;
    EgoNode *parent = args->parent;
    EgoNode *node = &laser->node;

    node->mark = 0xFF;
    node->last = node;
    node->first = node;
    node->parent = parent;
    node->pausable = 0;
    if (parent != 0) {
        node->next = parent;
        node->prev = parent->last;
        if (parent->last == parent) {
            parent->first = node;
        } else {
            parent->last->next = node;
        }
        parent->last = node;
        parent->count++;
    }

    {
        void *root = args->root;
        OpTimedHandler callback = EgoLzr_draw_graded_strip;
        TrailAttachment *ring = args->trail;
        void *first;
        ShapeAnimation *sprite;
        void *second;
        void *tip;
        s32 count;
        laser->root = root;
        first = laser;
        second = 0;
        sprite = args->sprite;
        count = 0;
        tip = args->tip;
        laser->cursor = 0;
        laser->cooldown = 0;
        {
            float f0 = 1.0f;
            TrailModel *model;
            model = args->model;
            laser->trail = ring;
            laser->tip = tip;
            laser->sprite = sprite;
            laser->stripOpacity = f0;
            laser->gapOpacity = f0;
            laser->model = model;
        }
        laser->gradedCallbackId = op_func_after_ot3d_set(callback, first, second, count);
    }
    laser->stripCallbackId = op_func_after_ot3d_set(EgoLzr_draw_strip, laser, 0, 0);
    if ((laser->projected = args->projected) != 0) {
        laser->center = 0x008080F0;
        laser->edge = 0x00202020;
    } else {
        laser->center = 0x28;
        laser->edge = 0x32;
    }
    args->obj->node.klass = &g_ego_lzr_class;
}
