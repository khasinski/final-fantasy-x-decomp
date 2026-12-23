#include "common.h"

#include "ovl_resident.h"
extern u8 D_01B00AF0[], D_01B00B08[], D_01B00850[], D_01B00B28[];
extern void *D_01B00640;
extern void total_annihilation_missile_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B261F0(void *);
extern void func_01B26C70(void *);
extern void EgoMovMat_init(void *);
extern void func_01B27870(void *);
extern void func_01B27E28(void *);
extern void func_01B28CC0(void *);
extern void func_01B20968(void *);

void total_annihilation_missile_start(u8 *obj, void *position, void *orientation, int angle, int kind, void *target, u8 *source, void *owner, float intensity)
{
    float vec[4];
    void *msg[12];
    void **p;
    u8 *pos;
    u8 *acc;
    u8 *rot;
    u8 *scale;
    u8 *matrix;
    u8 *component;
    float x;
    void *resource;

    p = msg;
    ((u8 **)p)[1] = (u8 *)total_annihilation_missile_task;
    msg[0] = obj;
    msg[2] = obj;
    EgoTask_init(p);

    component = obj + 0x2C0;
    msg[0] = D_01B00AF0;
    msg[1] = obj;
    EgoTaskTag_push_back(p);

    pos = obj + 0x50;
    msg[0] = pos;
    p[1] = D_01B00B08;
    func_01B261F0(p);
    sceVu0CopyVector(obj + 0x70, position);

    acc = obj + 0xB0;
    msg[0] = acc;
    msg[1] = pos;
    func_01B26C70(p);

    x = frnd() * 4.0f;
    vec[0] = (x + x) + -12.0f;
    vec[1] = (frnd() - 0.99f) * 1.3f + 0.7f;
    vec[2] = (frnd() - 0.99f) * 5.0f + -2.0f;
    vec[3] = 0.0f;
    sceVu0ApplyMatrix(obj + 0xD0, source + 0xA0, vec);
    msg[0] = obj + 0xE0;
    msg[1] = acc;
    func_01B26C70(p);
    *(float *)(obj + 0x104) = 0.1f;
    *(float *)(obj + 0x100) = 0.0f;
    *(float *)(obj + 0x108) = 0.0f;
    msg[0] = component;
    ((u8 **)p)[1] = D_01B00B08;
    msg[2] = pos;
    msg[3] = acc;
    EgoMovMat_init(p);

    rot = obj + 0x110;
    msg[0] = rot;
    p[1] = D_01B00B08;
    func_01B27870(p);
    *(int *)(obj + 0x130) = 0x8000;
    *(int *)(obj + 0x134) = 0;
    *(int *)(obj + 0x138) = 0;
    msg[0] = obj + 0x140;
    msg[1] = rot;
    func_01B27E28(p);
    *(int *)(obj + 0x160) = -0x400;
    *(int *)(obj + 0x164) = 0;
    *(int *)(obj + 0x168) = 0;
    scale = obj + 0x80;
    p[0] = scale;
    ((u8 **)p)[1] = D_01B00B08;
    func_01B261F0(p);

    matrix = obj + 0x170;
    {
        void **q = msg + 4;
        *(volatile float *)(obj + 0xA8) = 1.0f;
        *(volatile float *)(obj + 0xAC) = 0.00034f;
        *(void *volatile *)&q[1] = D_01B00B08;
        *(void *volatile *)&q[3] = D_01B00850;
        msg[8] = rot;
        msg[6] = component;
        msg[9] = scale;
        *(float *)(obj + 0xA4) = 1.0f;
        msg[4] = matrix;
        *(float *)(obj + 0xA0) = 1.0f;
        func_01B28CC0(q);
    }

    resource = op_oef2_a_get(D_01B00640, 4, 0);
    msg[0] = obj + 0x520;
    p[1] = D_01B00B28;
    msg[2] = matrix;
    msg[3] = resource;
    func_01B20968(p);

    *(void **)(obj + 0x30) = owner;
    *(void **)(obj + 0x2C) = target;
    *(int *)(obj + 0x20) = kind;
    *(int *)(obj + 0x18) = 0;
}
