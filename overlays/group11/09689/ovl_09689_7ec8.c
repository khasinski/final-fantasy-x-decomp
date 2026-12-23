#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern void ego_death_subpart_task(void *);
extern void func_01B09FD0(void *);
extern void func_01B0A1C8(void *);
extern void ego_death_sprite_batch_start(void *, void *);

extern u8 D_01B009E0[];

void ego_death_subpart_start(u8 *a0, void *a1, u8 *a2) {
    float mat[16];
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    Args6 *p = &arg.p;

    p->b = (void *)ego_death_subpart_task;
    arg.p.a = a0;
    arg.p.c = a0;
    EgoTask_init(p);

    arg.p.a = D_01B009E0;
    arg.p.b = a0;
    EgoTaskTag_push_back(p);

    arg.p.a = a0 + 0x30;
    p->b = D_01B009F8;
    func_01B0D668(p);

    arg.p.a = a1;
    arg.p.b = a0 + 0x50;
    func_01B0A510(p);

    *(float *)(a0 + 0x5C) = 1.0f;
    sceVu0InversMatrix(mat, a2 + 0xA0);
    sceVu0ApplyMatrix(a0 + 0x50, mat, a0 + 0x50);

    arg.p.a = a0 + 0x60;
    p->b = D_01B009F8;
    func_01B0D668(p);

    arg.p.a = a1;
    arg.p.b = a0 + 0x80;
    func_01B09FD0(p);

    {
        register void *e __asm__("$3") = D_01B007A0; /* DEBT(REG): pin to match ee-gcc register allocation */
        Args6 *q = &arg.u.q;
        q->b = D_01B009F8;
        arg.u.q.c = a2;
        arg.u.q.d = a0 + 0x30;
        q->e = e;
        arg.u.q.f = a0 + 0x60;
        arg.u.q.a = a0 + 0xC0;
        func_01B0E7F0(q);
    }

    arg.p.b = a0 + 0xC0;
    arg.p.a = a1;
    func_01B0A1C8(p);

    ego_death_sprite_batch_start(a0 + 0x210, a1);

    *(void **)(a0 + 0x10A0) = a1;
    *(float *)(a0 + 0x28) = *(float *)(a0 + 0x50);
    *(float *)(a0 + 0x2C) = *(float *)(a0 + 0x58);
    *(s32 *)(a0 + 0x18) = 0;
}
