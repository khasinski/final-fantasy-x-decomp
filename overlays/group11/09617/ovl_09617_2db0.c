#include "common.h"

#include "ovl_msg_types.h"
#include "externs.h"
extern void triumphant_grasp_scale_task(void *);


void triumphant_grasp_scale_start(u8 *a0, void *a1, void *a2) {
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    u8 *s2 = a0 + 0x30;
    u8 *s3 = a0 + 0x60;

    arg.p.a = a0;
    arg.p.b = (void *)triumphant_grasp_scale_task;
    arg.p.c = a0;
    EgoTask_init(&arg.p);

    arg.p.a = D_01B00B00;
    arg.p.b = a0;
    EgoTaskTag_push_back(&arg.p);

    arg.p.a = s2;
    arg.p.b = D_01B00B18;
    func_01B08CA8(&arg.p);

    *(volatile s32 *)(a0 + 0x5C) = 0;
    {
        register void *e __asm__("$3") = D_01B008C0; /* DEBT(REG): pin to match ee-gcc register allocation */
        Args6 *q = &arg.u.q;
        *(volatile float *)(a0 + 0x58) = 1.0f;
        q->b = D_01B00B18;
        *(void * volatile *)&arg.u.q.c = a1;
        arg.u.q.d = a2;
        q->e = e;
        *(void * volatile *)&arg.u.q.f = s2;
        *(volatile float *)(a0 + 0x50) = 1.0f;
        *(volatile float *)(a0 + 0x54) = 1.0f;
        arg.u.q.a = s3;
        func_01B0AA58(q);
    }

    arg.p.a = a0 + 0x1B0;
    arg.p.b = D_01B00B38;
    arg.p.c = s3;
    arg.p.d = D_01B0FDFC;
    arg.p.e = D_01B0FDD0;
    arg.p.f = 0;
    func_01B0DA30(&arg.p);

    *(s32 *)(a0 + 0x20) = 0;
    *(s32 *)(a0 + 0x1C) = 0;
    *(s32 *)(a0 + 0x18) = 0;
}
