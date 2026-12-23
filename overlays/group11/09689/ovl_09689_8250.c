#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern void ego_death_cluster_task(void *);
extern void func_01B0DB38(void *);
extern void func_01B0A858(void *);
extern void func_01B0E878(void *);
extern void ego_death_subpart_start(void *, void *, void *);

extern u8 D_01B009E0[];
extern u8 D_01B00770[];
extern u8 D_01B009F4;

typedef struct {
    void *a;
    u8 pad04;
    u8 b;
} Args2B_09689_8250;

void ego_death_cluster_start(u8 *a0, u8 *a1) {
    float v0[4];
    float v1[4];
    union {
        Args6 p;
        Args2B_09689_8250 pb;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    Args6 *p = &arg.p;

    p->b = (void *)ego_death_cluster_task;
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
    arg.p.b = v0;
    func_01B0A510(p);

    arg.p.a = a1 + 0xA0;
    p->b = v1;
    func_01B0A510(p);
    sceVu0AddVector(v0, v0, v1);

    arg.p.a = a1 + 0x140;
    p->b = v1;
    func_01B0A510(p);
    sceVu0AddVector(v0, v0, v1);

    arg.p.a = a1 + 0x1E0;
    p->b = v1;
    func_01B0A510(p);
    sceVu0AddVector(v0, v0, v1);

    sceVu0ScaleVector(a0 + 0x50, v0, 0.25f);
    *(float *)(a0 + 0x5C) = 1.0f;

    arg.p.a = a0 + 0x60;
    p->b = D_01B009F8;
    func_01B0DB38(p);

    arg.p.a = a1;
    arg.p.b = a0 + 0x80;
    func_01B0A858(p);

    {
        void *c = D_01B007D0;
        register void *f __asm__("$5") = D_01B00770; /* DEBT(REG): pin to match ee-gcc register allocation */
        Args6 *q = &arg.u.q;
        arg.u.q.d = a0 + 0x30;
        arg.u.q.a = a0 + 0x90;
        q->b = D_01B009F8;
        q->c = c;
        arg.u.q.e = a0 + 0x60;
        q->f = f;
        func_01B0E7F0(q);
    }

    arg.pb.a = a0 + 0x90;
    arg.pb.b = D_01B009F4;
    func_01B0E878(p);

    ego_death_subpart_start(a0 + 0x1080, a1, a0 + 0x90);
    ego_death_subpart_start(a0 + 0x2130, a1 + 0xA0, a0 + 0x90);
    ego_death_subpart_start(a0 + 0x31E0, a1 + 0x140, a0 + 0x90);
    ego_death_subpart_start(a0 + 0x4290, a1 + 0x1E0, a0 + 0x90);

    *(void **)(a0 + 0x1070) = a1;
    *(float *)(a0 + 0x28) = *(float *)(a0 + 0x50);
    *(float *)(a0 + 0x2C) = *(float *)(a0 + 0x58);
    *(s32 *)(a0 + 0x18) = 0;
}
