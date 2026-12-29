/* Shared P6 -O0 helper: position node update (hash 05c5b2, 492B). */
#include "ego_chr_pos2.h"

extern void EgoVec_visit(void *);
extern void ego_chr_get_pos(void *, void *);
extern void ego_chr_get_bottom_pos(void *, void *);
extern void ego_chr_get_optpos(void *, int, void *);
extern void ego_chr_get_center_pos(void *, void *);
extern void ego_chr_get_top_pos(void *, void *);
extern void ego_chr_get_btl_pos(void *, void *);
extern void ego_chr_get_ground_pos(void *, void *);

void EgoChrPos2_visit(register EgoIter *it)
{
    EgoChrPos2 *obj;
#ifdef FFX_EFFECT_JP_060
    EgoNode *root = it->cur;
    EgoNode *child;

    if (root->mark == it->mark) {
        it->done = 0;
        return;
    }
    child = root->last;
    while (child != root) {
        it->cur = child;
        child = child->prev;
        it->cur->klass->methods[EGO_NODE_VISIT].visit(it);
    }
    it->cur = root;
    root->mark = it->mark;
    it->done = 1;
#else
    int zero;

    EgoVec_visit(it);
#endif
    if ((it->done & 1) == 0) {
        return;
    }
    obj = (EgoChrPos2 *)it->cur;
    switch (obj->mode) {
    case 0:
        ego_chr_get_pos(obj->chr, &obj->base.v);
        break;
    case 1:
        ego_chr_get_bottom_pos(obj->chr, &obj->base.v);
        break;
    case 2:
        ego_chr_get_optpos(obj->chr, obj->bone, &obj->base.v);
        break;
    case 3:
        ego_chr_get_center_pos(obj->chr, &obj->base.v);
        break;
#ifndef FFX_EFFECT_JP_060
    case 4:
        ego_chr_get_top_pos(obj->chr, &obj->base.v);
        break;
    case 5:
        ego_chr_get_btl_pos(obj->chr, &obj->base.v);
        break;
    case 6:
        ego_chr_get_ground_pos(obj->chr, &obj->base.v);
        break;
#endif
    }
    obj->base.v.x += obj->offX;
    obj->base.v.y += obj->offY;
    obj->base.v.z += obj->offZ;
#ifdef FFX_EFFECT_JP_060
    child = 0;
#else
    zero = 0;
#endif
}
