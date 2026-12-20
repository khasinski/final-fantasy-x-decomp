#include "scene.h"
#include "externs.h"

#define COPY_VEC(dst, src) __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")

extern s32 D_01B00B20[];

extern void func_002DD128(float (*m)[4]);
extern void func_01B067B8(SeededTrail *a0, float (*m)[4], float *v);
extern void func_01B06738(SeededTrail *a0, ShapeAnimation *tex);

void func_01B04070(P8Task *a0)
{
    float m00[4][4];
    float v40[4];
    Scene9688 *g = D_01B0DCA8;
    TrailGroup *sub = &g->subA;
    SeededTrail *trail;

    if (sub->remaining > 0) {
        sub->remaining--;
    }
    trail = &sub->trail;
    func_01B066A0(v40);
    if (sub->remaining <= 0) {
        if (sub->mode == 0 && trail->steps > 0) {
            trail->steps--;
            COPY_VEC(v40, sub->position);
        } else {
            func_01B09968(a0);
            return;
        }
    } else {
        func_01B04018(sub->mode, v40);
        COPY_VEC(sub->position, v40);
    }

    if (sub->mode == 0) {
        func_002DD128(m00);
        m00[2][2] = 0.2f;
        m00[1][1] = 0.2f;
        m00[0][0] = 0.2f;
        func_01B067B8(trail, m00, v40);
    }
}

void func_01B04168(SeededTrail *a0)
{
    ShapeAnimation *tex = *func_01B0A1D8(&D_01B0DBE0, 11);
    func_01B06738(a0, tex);
    a0->steps = 0x10;
    a0->spacing = 1.0f;
    a0->endScale = 0.5f;
    a0->startColor.rgba[3] = 0x40;
}

void func_01B041D0(void)
{
    Scene9688 *g = D_01B0DCA8;
    TrailGroup *sub = &g->subA;

    if (sub->mode == 0) {
        func_01B04168(&sub->trail);
    }
    if (sub->mode != 1) {
        sub->remaining = 0x71;
        func_01B09AB0(func_01B098E8(func_01B04070));
    }
}

void func_01B04240(void)
{
    Scene9688 *g = D_01B0DCA8;
    TrailGroup *sub = &g->subA;
    s32 idx;
    P8PObj *it;
    float f;

    func_01B0A0B8(&D_01B0DBE0, sub->source);
    idx = D_01B00B20[sub->mode];
    it = &g->items[idx];
    func_01B09C48(&D_01B0DBE0, it, idx, 0, 0, 0, 0.2f);
    func_01B066A0(it->trans.f);
    it->rot.v.y = g->heading;
    it->offset.v.y = 3.0f;
    it->offset.v.z = -3.0f;
}
