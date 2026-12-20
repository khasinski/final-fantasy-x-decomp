#include "p8_types.h"
#include "shape_particle.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"

extern ShapeParticle *func_01B07C40(void);

void ovl_09314_1578(P8Task *a0)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    s32 i;

    a0->arg.value--;
    if (a0->arg.value <= 0) {
        func_01B04218(a0);
        return;
    }

    func_01B01BD8(-1, &v00, 3);
    v00.y -= 1.0f;
    v20.x = 0.0f;
    v20.z = 0.0f;
    v20.w = 0.0f;
    v10.x = 0.0f;
    v10.y = 0.0f;
    v10.w = 1.0f;

    for (i = 0; i < 6; i++) {
        ShapeParticle *s1 = func_01B07C40();
        if (s1 == 0) {
            return;
        }
        func_01B058C0(s1, func_002B49A0(D_01B0E110, 9, 0));
        MMI_COPY_VEC_A3(&s1->position, &v00);
        v20.y = func_002B3DB0(6.2831855f);
        v10.z = func_002B3DB0(10.0f) + 20.0f;
        func_01B05330(&v20, &s1->position, &v10);
        s1->velocity[0] = 0.0f;
        s1->velocity[1] = 0.0f;
        s1->velocity[2] = 0.0f;
        s1->angle = func_002B3DB0(6.2831855f);
        {
            float sz = (func_002B3DF8(0.5f) + 1.0f) * 0.3f;
            s1->life = -1;
            s1->colorDuration = 0;
            s1->scale = sz;
            s1->endColor.rgba[3] = 16;
        }
    }
}
