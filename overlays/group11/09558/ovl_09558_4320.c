#include "scene.h"
#include "externs.h"



void passado_muzzle_aura_start(AttachedEffect *s0, EgoStdMat *s5) {
    EgoStdMat *s4 = &s0->transform;
    EgoVec *s2 = &s0->origin;
    EgoVec *s3 = &s0->scale;
    EffectArgs args;

    args[0] = s0;
    args[1] = (void *)passado_muzzle_aura_task;
    args[2] = s0;
    EgoTask_init(args);

    args[0] = D_01B00B80;
    args[1] = s0;
    EgoTaskTag_push_back(args);

    args[0] = s2;
    args[1] = D_01B00B98;
    func_01B0B2C0(args);

    s0->origin.v.x = 0.0f;
    s0->origin.v.y = -4.5f;
    s0->origin.v.z = -1.5f;
    s0->origin.v.w = 1.0f;
    args[0] = s3;
    args[1] = D_01B00B98;
    func_01B0B2C0(args);

    s0->scale.v.x = 1.0f;
    s0->scale.v.y = 1.0f;
    s0->scale.v.z = 1.0f;
    *(float *)&s0->scale.v.w = 120.0f;

    {
        void **link = &args[LINK_START];
        *(volatile void **)&link[LINK_PARENT] = D_01B00B98;
        args[LINK_START + LINK_SOURCE] = s5;
        args[LINK_START + LINK_ORIGIN] = s2;
        *(volatile void **)&link[LINK_ROTATION] = D_01B00940;
        args[LINK_START + LINK_SCALE] = s3;
        args[LINK_START + LINK_TRANSFORM] = s4;
        func_01B0CAE0(link);
    }

    {
        void **p = args;
        p[EFFECT_INSTANCE] = s0->effect;
        p[EFFECT_PARENT] = D_01B00BB8;
        p[EFFECT_TRANSFORM] = s4;
        p[EFFECT_DATA] = D_01B110FC;
        args[EFFECT_RESOURCE] = D_01B110D0;
        args[EFFECT_MODE] = 0;
        func_01B0EC40(p);
    }

    s0->state = 0;
}
