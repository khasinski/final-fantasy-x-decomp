#include "position_trail.h"
#include "ovl_resident.h"
#include "externs.h"

extern void EgoTask_init(void *a0);
extern void EgoTaskTag_push_back(void *a0);
extern void func_01B261F0(void *a0);
extern void func_01B27870(void *a0);
extern void func_01B28CC0(void *a0);
extern void func_01B2BC98(void *a0);

extern u8 D_01B008E0[];
extern void *D_01B00640;

void total_annihilation_orb_trail_start(PositionTrail *trail, EgoStdMat *source)
{
    void *m[10];
    EgoIVec *rotation;

    m[0] = trail;
    m[1] = total_annihilation_orb_trail_task;
    m[2] = trail;
    EgoTask_init(m);

    m[0] = D_01B00AF0;
    m[1] = trail;
    EgoTaskTag_push_back(m);

    m[0] = &trail->position;
    m[1] = D_01B00B08;
    func_01B261F0(m);
    sceVu0CopyVector(&trail->position.v, &source->mA0[3]);

    m[0] = &trail->scale;
    m[1] = D_01B00B08;
    func_01B261F0(m);
    sceVu0CopyVector(&trail->scale.v, &source->n2->v);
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
    trail->animation = op_oef2_a_get(D_01B00640, 9, 0);
    trail->state = 0;
}
