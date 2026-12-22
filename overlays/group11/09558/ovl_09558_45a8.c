#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B007BC;
extern u8 D_01B007C8;

extern float func_001B6410(u32);

void func_01B045A8(SecondaryEffect *s6, EgoStdMat *s8, void *s7, EgoVec *a3, s32 last) {
    EgoFloat4 offset;
    EffectArgs args;
    float f24;

    (void)last;
    f24 = func_001B6410(D_01B007C8);
    if (f24 > 20.0f) {
        f24 = 20.0f;
    }
    f24 *= 0.1f;

    {
        void **p = args;
        *(volatile void **)&p[1] = (void *)func_01B04488;
        args[0] = s6;
        args[2] = s6;
        func_01B0FBF0(p);
    }
    {
        void **p = args;
        args[1] = s6;
        args[0] = D_01B00B80;
        func_01B0FFF8(p);
    }
    {
        void **p = args;
        args[0] = &s6->origin;
        p[1] = D_01B00B98;
        func_01B0B2C0(p);
    }
    {
        void **p = args;
        args[0] = s7;
        args[1] = &s6->origin.v;
        func_01B07590(p);
    }

    offset.x = f24 * ((func_001ACED8() - 0.99f) * 14.0f + -7.0f);
    offset.y = f24 * ((func_001ACED8() - 0.99f) * 14.0f + -7.0f);
    offset.z = f24 * ((func_001ACED8() - 0.99f) * 5.0f + 4.0f);
    offset.w = 0.0f;
    func_002DCE08(&offset, s8->mE0, &offset);
    func_002DD020(&s6->origin.v, &s6->origin.v, &offset);
    s6->origin.v.w = 1.0f;

    {
        void **p = args;
        args[0] = &s6->scale;
        *(volatile void **)&p[1] = D_01B00B98;
        func_01B0B2C0(p);
    }

    s6->scale.v.x = 1.0f;
    s6->scale.v.y = 1.0f;
    s6->scale.v.z = 1.0f;
    {
        float f0 = (func_001ACED8() - 0.99f) + 0.5f;
        void **link = &args[LINK_START];
        args[LINK_START + LINK_TRANSFORM] = &s6->transform;
        link[LINK_PARENT] = D_01B00B98;
        link[LINK_SOURCE] = D_01B00970;
        args[LINK_START + LINK_ORIGIN] = &s6->origin;
        *(float *)&s6->scale.v.w = f0;
        args[LINK_START + LINK_SCALE] = &s6->scale;
        args[LINK_START + LINK_ROTATION] = a3;
        func_01B0CAE0(link);
    }

    {
        void **p = args;
        args[EFFECT_INSTANCE] = s6->effect;
        *(volatile void **)&p[EFFECT_PARENT] = D_01B00BB8;
        args[EFFECT_TRANSFORM] = &s6->transform;
        args[EFFECT_DATA] = D_01B110FC;
        *(volatile void **)&p[EFFECT_RESOURCE] = D_01B110D0;
        *(volatile void **)&p[EFFECT_MODE] = (void *)2;
        func_01B0EC40(p);
    }

    func_001C5E90((int)D_01B007BC, D_01B007C8, 0);
    func_0014D3F0(7, 1, func_002B49A0(D_01B007A8, 5, 0));

    s6->target = s8;
    s6->state = 0;
}
