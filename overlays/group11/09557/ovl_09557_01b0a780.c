#include "p6_overlay.h"

#include "ovl_resident.h"
typedef struct ObjA780 {
    EgoNode node;        /* 0x00 */
    u8 pad1C[4];
    float v[4];         /* 0x20 */
    float f30;          /* 0x30 */
    float f34;          /* 0x34 */
    float f38;          /* 0x38 */
} ObjA780;

extern void func_01B0AB78(EgoIter *);
extern void ego_vec3_scale(void *, void *, float);
extern void vu0_vec3_sub(void *, void *, void *);

void EgoVecGdHit_visit(register EgoIter *s0)
{
    float v[4];
    float w[4];
    ObjA780 *o;
    ObjA780 *p;
    float t;
    float k;

    func_01B0AB78(s0);
    if (!((u8)(s0->done & 1))) {
        return;
    }
    o = (ObjA780 *)s0->cur;
    p = (ObjA780 *)o->node.parent;
    sceVu0AddVector(v, p->v, o->v);
    if (v[1] > o->f38) {
        v[1] = v[1] - o->f38;
        t = v[1] / o->v[1];
        ego_vec3_scale(w, o->v, t);
        vu0_vec3_sub(v, o->v, w);
        k = -o->f30;
        o->v[1] = w[1] * k;
        v[1] = o->f38 + w[1] * k;
        k = o->f34;
        o->v[0] = w[0] * k;
        o->v[2] = w[2] * k;
        v[0] = v[0] + (p->v[0] + w[0] * k);
        v[2] = v[2] + (p->v[2] + w[2] * k);
    }
    sceVu0CopyVector(p->v, v);
}
