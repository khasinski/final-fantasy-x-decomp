#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern void triumphant_grasp_grab_task(void *);
extern void EgoMovMat_init_scaled(void *);
extern void func_01B05D48(void *);


void triumphant_grasp_grab_start(u8 *a0, void *a1, void *a2, void *a3) {
    float mat[16];
    float vec[4];
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    Args6 *p = &arg.p;

    p->b = (void *)triumphant_grasp_grab_task;
    arg.p.a = a0;
    arg.p.c = a0;
    EgoTask_init(p);

    arg.p.a = D_01B00B00;
    arg.p.b = a0;
    EgoTaskTag_push_back(p);

    {
        register u8 *b18 __asm__("$18") = D_01B00B18; /* DEBT(REG): pin to match ee-gcc register allocation */
        arg.p.a = a0 + 0x60;
        p->b = b18;
        func_01B08CA8(p);

        arg.p.a = a1;
        arg.p.b = a0 + 0x80;
        func_01B05610(p);

        arg.p.a = a0 + 0xF0;
        p->b = b18;
        func_01B09DA0(p);

        arg.p.a = a1;
        arg.p.b = a0 + 0x110;
        func_01B05E98(p);

        {
            Args6 *q = &arg.u.q;
            q->b = b18;
            q->c = D_01B008F0;
            arg.u.q.d = a0 + 0xF0;
            arg.u.q.e = a0 + 0x60;
            arg.u.q.a = a0 + 0x120;
            arg.u.q.f = a1;
            EgoMovMat_init_scaled(q);
        }
    }

    arg.p.a = a2;
    *(u8 *)(a0 + 0x26C) = 1;
    arg.p.b = mat;
    func_01B05D48(p);

    vec[0] = 500.0f;
    vec[1] = -2000.0f;
    vec[2] = -16200.001f;
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(a0 + 0x2C0, mat, vec);

    *(float *)(a0 + 0x2C4) += 25.0f;
    arg.p.b = a0 + 0x120;
    arg.p.a = a1;
    func_01B05808(p);

    *(void **)(a0 + 0x38) = a3;
    *(void **)(a0 + 0x34) = a2;
    *(void **)(a0 + 0x30) = a1;
    *(s32 *)(a0 + 0x28) = 0;
    *(s32 *)(a0 + 0x1C) = 0;
    *(s32 *)(a0 + 0x18) = 0;
}
