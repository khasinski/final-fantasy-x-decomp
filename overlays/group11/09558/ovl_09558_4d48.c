#include "scene.h"
#include "externs.h"



void passado_volley_start(EffectBatch *s4, EgoStdMat *s5, EgoStdMat *s8, void *s7, EgoVec *s6) {
    s32 i;

    EffectArgs args;

    args[0] = s4;
    args[1] = (void *)passado_volley_task;
    args[2] = s4;
    EgoTask_init(args);

    args[0] = D_01B00B80;
    args[1] = s4;
    EgoTaskTag_push_back(args);

    args[0] = &s4->origin;
    args[1] = D_01B00B98;
    func_01B0B2C0(args);

    s4->origin.v.x = 0.0f;
    s4->origin.v.y = -4.5f;
    s4->origin.v.z = -3.2f;
    s4->origin.v.w = 1.0f;
    args[0] = &s4->scale;
    args[1] = D_01B00B98;
    func_01B0B2C0(args);

    s4->scale.v.x = 1.0f;
    s4->scale.v.y = 1.0f;
    s4->scale.v.z = 1.0f;
    *(float *)&s4->scale.v.w = 75.0f;

    {
        void **link = &args[LINK_START];
        *(volatile void **)&link[LINK_PARENT] = D_01B00B98;
        args[LINK_START + LINK_TRANSFORM] = &s4->transform;
        args[LINK_START + LINK_ORIGIN] = &s4->origin;
        *(volatile void **)&link[LINK_ROTATION] = D_01B00940;
        args[LINK_START + LINK_SCALE] = &s4->scale;
        args[LINK_START + LINK_SOURCE] = s5;
        func_01B0CAE0(link);
    }

    {
        void **p = args;
        p[EFFECT_INSTANCE] = s4->effect;
        p[EFFECT_PARENT] = D_01B00BB8;
        p[EFFECT_TRANSFORM] = &s4->transform;
        p[EFFECT_DATA] = D_01B110FC;
        args[EFFECT_RESOURCE] = D_01B110D0;
        args[EFFECT_MODE] = (void *)1;
        func_01B0EC40(p);
    }

    for (i = 0; i < 5; i++) {
        s4->meshes[i].state = 20000;
        s4->secondary[i].state = 20000;
    }

    s4->rotation = s6;
    s4->context = s7;
    s4->target = s8;
    s4->source = s5;
    s4->state = 0;
}
