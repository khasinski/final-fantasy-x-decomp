#include "p6_overlay.h"

/* F2 TU rank 51: positional sound emitter node (node visit). Compiled with -O0. */

int op_oef2_se_on(struct PtrHolder8 *se, int vol, int b);
struct PtrHolder8;
int op_oef2_se_3d_on(struct PtrHolder8 *ent, int a, int b);
struct PtrHolder8;
int op_oef2_se_3d_move(struct PtrHolder8 *ent, int a, int b);
void func_01B0A640(EgoIter *it);

void func_01B0A370(register EgoIter *it)
{
    EgoSe *obj = (EgoSe *)it->cur;
    EgoFloat4 pos;
    EgoIter m0;
    EgoIter m1;

    func_01B0A640(it);
    if (!(it->done & 1)) {
        return;
    }
    m0.cur = &obj->pos->node;
    m0.mark = it->mark;
    m0.cur->klass->methods[EGO_NODE_VISIT].visit(&m0);
    m1.cur = &obj->frame->node;
    m1.mark = it->mark;
    m1.cur->klass->methods[EGO_NODE_VISIT].visit(&m1);
    sceVu0ApplyMatrix(&pos, obj->frame->mA0, &obj->pos->v);
    if (obj->flags & 1) {
        if (--obj->delay == -1) {
            if (obj->flags & 2) {
                op_oef2_se_on(obj->se, obj->vol, obj->w28);
            } else {
                op_oef2_se_3d_on(obj->se, (int)&pos, obj->w28);
            }
            obj->flags &= ~1;
        }
    } else if (!(obj->flags & 2)) {
        op_oef2_se_3d_move(obj->se, (int)&pos, obj->w28);
    }
}
