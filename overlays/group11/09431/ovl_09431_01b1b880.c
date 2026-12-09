#include "position_trail.h"

extern void func_01B2CC48(void *a0);
extern void func_01B2D050(void *a0);
extern void func_01B261F0(void *a0);
extern void func_01B27870(void *a0);
extern void func_01B28CC0(void *a0);
extern void func_01B2BC98(void *a0);
extern void *func_002B49A0(void *a0, s32 a1, s32 a2);

extern u8 D_01B00AF0[];
extern u8 D_01B00B08[];
extern u8 D_01B008E0[];
extern u8 D_01B00B28[];
extern void *D_01B2E0D4;
extern u8 D_01B2E0A8[];
extern void *D_01B00640;

void func_01B1B880(PositionTrail *trail, P6Obj150 *source)
{
    void *m[10];
    P6RotNode30 *rotation;

    m[0] = trail;
    m[1] = func_01B1B290;
    m[2] = trail;
    func_01B2CC48(m);

    m[0] = D_01B00AF0;
    m[1] = trail;
    func_01B2D050(m);

    m[0] = &trail->position;
    m[1] = D_01B00B08;
    func_01B261F0(m);
    func_002DD0B0(&trail->position.v, &source->mA0[3]);

    m[0] = &trail->scale;
    m[1] = D_01B00B08;
    func_01B261F0(m);
    func_002DD0B0(&trail->scale.v, &source->n2->v);
    trail->scale.v.w *= 350.0f;

    m[0] = &trail->rotation;
    m[1] = D_01B00B08;
    func_01B27870(m);

    rotation = source->n1;
    trail->rotation.v.x = rotation->v.x + 0x8000;
    trail->rotation.v.y = rotation->v.y;
    trail->rotation.v.z = rotation->v.z;

    {
        void **link = m + 4;
        m[4] = &trail->transform;
        link[1] = D_01B00B08;
        link[2] = D_01B008E0;
        m[7] = &trail->position;
        m[8] = &trail->rotation;
        m[9] = &trail->scale;
        func_01B28CC0(link);
    }

    m[0] = trail->drawable;
    m[1] = D_01B00B28;
    m[2] = &trail->transform;
    m[3] = D_01B2E0D4;
    m[4] = D_01B2E0A8;
    m[5] = (void *)7;
    func_01B2BC98(m);

    trail->source = source;
    trail->animation = func_002B49A0(D_01B00640, 9, 0);
    trail->state = 0;
}
