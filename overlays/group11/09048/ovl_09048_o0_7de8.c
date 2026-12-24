/* Shared P6 -O0 helper: position node update (hash 05c5b2, 492B). */
#include "p6_overlay.h"

#include "../../types/P6PosNode.h"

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
    EgoPosNode *obj;
    int zero;

    EgoVec_visit(it);
    if ((it->done & 1) == 0) {
        return;
    }
    obj = (EgoPosNode *)it->cur;
    switch (obj->mode) {
    case 0:
        ego_chr_get_pos(obj->chr, &obj->v);
        break;
    case 1:
        ego_chr_get_bottom_pos(obj->chr, &obj->v);
        break;
    case 2:
        ego_chr_get_optpos(obj->chr, obj->bone, &obj->v);
        break;
    case 3:
        ego_chr_get_center_pos(obj->chr, &obj->v);
        break;
    case 4:
        ego_chr_get_top_pos(obj->chr, &obj->v);
        break;
    case 5:
        ego_chr_get_btl_pos(obj->chr, &obj->v);
        break;
    case 6:
        ego_chr_get_ground_pos(obj->chr, &obj->v);
        break;
    }
    obj->v.x += obj->off_x;
    obj->v.y += obj->off_y;
    obj->v.z += obj->off_z;
    zero = 0;
}
