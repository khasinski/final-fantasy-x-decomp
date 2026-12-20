#include "common.h"
#include "shape_particle.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
extern s32 D_01B069F4;
extern u8 D_01B069F8[];

extern void func_01B01B60(s32, s32, void *, void *);
extern ShapeParticle *func_01B05AB0(void);
extern void **func_01B04570(void *, s32);
extern void func_01B053A8(void *, void *);

void ovl_09287_0df0(void)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    s32 i;

    if (D_01B069F4 <= 0) {
        return;
    }
    D_01B069F4--;
    func_01B01B60(-1, 6, 0, &v10);
    v10.y += 5.0f;
    v30.x = -800.0f;
    v30.y = 0.0f;
    v30.z = 0.0f;
    v30.w = 1.0f;
    func_01B01B60(-1, 6, &v30, &v20);

    i = 0;
    do {
        ShapeParticle *s0 = func_01B05AB0();
        s32 sz;

        if (s0 == 0) {
            return;
        }
        if ((i & 1) == 0) {
            MMI_COPY_VEC_A3(&v00, &v10);
        } else {
            MMI_COPY_VEC_A3(&v00, &v20);
        }
        func_01B053A8(s0, *func_01B04570(D_01B069F8, 1));
        s0->position[0] = v00.x + func_002B3DB0(5.0f);
        s0->position[1] = v00.y + func_002B3DB0(5.0f);
        s0->position[2] = v00.z + func_002B3DB0(5.0f);
        s0->position[3] = 1.0f;
        s0->velocity[0] = (func_001ACED8() - 1.5f) * 0.6f;
        s0->velocity[1] = (func_001ACED8() - 1.5f) * 0.8f - 0.38f;
        s0->velocity[2] = (func_001ACED8() - 1.5f) * 0.6f;
        s0->angle = func_002B3DB0(3.1415927f);
        s0->scale = (func_002B3DB0(1.0f) + 1.0f) * 0.03f;
        sz = (func_002EFD78() % 16) + 16;
        s0->endColor.rgba[3] = 0;
        s0->life = sz;
        s0->colorDuration = sz;
        i++;
    } while (i < 8);

    i = 0;
    do {
        ShapeParticle *s0 = func_01B05AB0();
        s32 sz;

        if (s0 == 0) {
            return;
        }
        if ((i & 1) == 0) {
            MMI_COPY_VEC_A3(&v00, &v10);
        } else {
            MMI_COPY_VEC_A3(&v00, &v20);
        }
        func_01B053A8(s0, *func_01B04570(D_01B069F8, 0));
        s0->position[0] = v00.x + func_002B3DB0(5.0f);
        s0->position[1] = v00.y + func_002B3DB0(5.0f);
        s0->position[2] = v00.z + func_002B3DB0(5.0f);
        s0->position[3] = 1.0f;
        s0->velocity[0] = (func_001ACED8() - 1.5f) * 0.6f;
        s0->velocity[1] = (func_001ACED8() - 1.5f) * 0.8f - 0.38f;
        s0->velocity[2] = (func_001ACED8() - 1.5f) * 0.6f;
        s0->angle = func_002B3DB0(3.1415927f);
        s0->scale = (func_002B3DB0(1.0f) + 1.0f) * 0.15f;
        sz = (func_002EFD78() % 16) + 16;
        s0->startColor.rgba[3] = 64;
        s0->endColor.rgba[3] = 0;
        s0->startColor.rgba[1] = 160;
        s0->endColor.rgba[1] = 160;
        s0->life = sz;
        s0->colorDuration = sz;
        i++;
    } while (i < 2);
}
