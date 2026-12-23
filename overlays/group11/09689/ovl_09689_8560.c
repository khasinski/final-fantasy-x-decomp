#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern void ego_death_burst_wait_task(void *);

extern u8 D_01B009E0[];

void ego_death_burst_start(u8 *a0, void *a1) {
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    u8 *s3 = a0 + 0x170;
    u8 *s4 = a0 + 0x1A0;
    u8 *s5 = a0 + 0x20;
    float f20;

    arg.p.a = a0;
    arg.p.b = (void *)ego_death_burst_wait_task;
    arg.p.c = a0;
    EgoTask_init(&arg.p);

    f20 = 1.0f;
    arg.p.a = D_01B009E0;
    arg.p.b = a0;
    EgoTaskTag_push_back(&arg.p);

    arg.p.a = s3;
    arg.p.b = D_01B009F8;
    func_01B0D668(&arg.p);

    sceVu0CopyVector(a0 + 0x190, a1);
    *(float *)(a0 + 0x19C) = f20;

    arg.p.a = s4;
    arg.p.b = D_01B009F8;
    func_01B0D668(&arg.p);

    *(float *)(a0 + 0x1C8) = f20;
    {
        u8 *c = (u8 *)0x01B00000;
        float f0 = 0.2f;
        Args6 *q = &arg.u.q;
        __asm__("" : "+r"(c) : "m"(*(float *)(a0 + 0x1C8)), "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        arg.u.q.a = s5;
        c += 0x7D0;
        *(float *)(a0 + 0x1C0) = f20;
        __asm__("" : "+r"(c) : "m"(arg.u.q.a), "m"(*(float *)(a0 + 0x1C0)) : "$5"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            register u8 *e __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            __asm__("" : "+r"(e)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(float *)(a0 + 0x1C4) = f20;
            e += 0x7A0;
            __asm__("" : "+f"(f0) : "r"(e)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(float *)(a0 + 0x1CC) = f0;
            __asm__("" : "+r"(q) : "m"(*(float *)(a0 + 0x1CC))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                Args6 *a0q = q;
                __asm__("" : "+r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                q->b = D_01B009F8;
                q->c = c;
                arg.u.q.d = s3;
                q->e = e;
                arg.u.q.f = s4;
                func_01B0E7F0(a0q);
            }
        }
    }

    arg.p.a = a0 + 0x1D0;
    arg.p.b = D_01B00A18;
    arg.p.c = s5;
    arg.p.d = D_01B12D24;
    arg.p.e = D_01B12CF8;
    arg.p.f = (void *)1;
    func_01B10950(&arg.p);

    *(s32 *)(a0 + 0x18) = 0;
}
