/* tu_335 0x2d1d68-0x2d25c8: low; ~Tk (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: timed callback queue (see w10.h). */
#define func_002D24F8 _hdr_func_002D24F8
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/op_sif_ext.h"
#undef func_002D24F8

void func_002D1D68(s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        D_0078ACBC++;
    }
}

s32 func_002D1DA0(void) {
    return D_0078ACBC;
}

extern char D_00575FD8[];
extern char D_00575FE0[];
s32 func_002E2070(void *);

void func_002D1DB0(void *arg)
{
    u8 buf[16];

    while (1) {
        func_002F8420((s32)arg);
        if (func_002D92B8() & 0x800) {
            sceDevctl(D_00575FD8, 0x5003, 0, 0, 0, 0);
        }
        while (sceDevctl(D_00575FE0, 0x4806, 0, 0, 0, 0) < 0) {
            func_002D1D68(0x186A0);
        }
        while (func_002E2070(buf) == 0) {
            func_002D1D68(0x186A0);
        }
    }
}

void D_002D1E68(int sid)
{
    func_002F8410(sid);
}

extern u8 D_00788C20[];
extern u8 D_00584670[];
void func_002D1DB0(void *);
void D_002D1E68(int);

void func_002D1E70(void)
{
    ThreadParam th;
    SemaParam sem;
    s32 sid;

    sem.initCount = 0;
    sem.maxCount = 1;
    sem.option = 0;
    sid = CreateSema(&sem);
    th.stackSize = 0x1000;
    th.gpReg = D_00584670;
    th.entry = func_002D1DB0;
    th.stack = D_00788C20;
    th.initPriority = 1;
    func_002F8200(func_002F81E0(&th), (void *)sid);
    if (func_002D92B8() & 0x400) {
        sceCdPOffCallback(D_002D1E68, sid);
    }
}

s32 func_002D1F18(s32 mode) {
    mode = W10_CLAMP_IDX(mode);
    return D_0078ACA0[mode];
}

void func_002D1F48(s32 mode, void (*v)(void)) {
    if (mode < 3) {
        mode = W10_CLAMP_IDX(mode);
        D_0078ACB0[mode] = v;
    }
}

void (*func_002D1F88(s32 mode))(void) {
    mode = W10_CLAMP_IDX(mode);
    return D_0078ACB0[mode];
}

void func_002D1FB8(s32 i) {
    func_002F8410(D_00788BC0[i]);
}

void TkSignalSemaBGThread(void) {
    func_002F8400(D_0078AC58[0]);
}

void (*TkRegistBGThreadFunc(void (*fn)(void)))(void) {
    void (*old)(void) = D_0078AC60[0];

    D_0078AC60[0] = fn;
    return old;
}

void TkWaitSemaBGThread(void) {
    func_002F8420(D_0078AC58[0]);
}

void func_002D2000(void) {
    func_002F8410(D_0078AC80);
}

void func_002D2010(void) {
    SemaParam st;

    func_002F8450(D_0078AC80, &st);
    if (st.numWaitThreads != 0) {
        func_002F8400(D_0078AC80);
    }
}

s32 func_002D2050(void) {
    return D_0078AC80;
}

void func_002D2060(ThreadParam *p) {
    for (;;) {
        volatile s32 tid = func_002F82D0(); /* DEBT(FAKE): volatile keeps unused stack slot for tid */
        func_002F8420(D_00788BC0[p->option]);
        if (D_0078ACB0[p->option] != 0) {
            D_0078ACB0[p->option]();
        }
    }
}

void TkSetVsyncHandler(void (*handler)(void))
{
    if (D_0078ACAC != -1) {
        func_002F8E08(2);
        RemoveIntcHandler(2,D_0078ACAC);
        D_0078ACAC = -1;
    }
    if (handler && D_0078ACAC == -1) {
        D_0078ACAC = AddIntcHandler(2,handler,-1);
        func_002F8E70(2);
    }
}

void func_002D2168(void) {
    TkSetVsyncHandler(func_002D3E78);
}

void TkClearVsyncHandler(void) {
    TkSetVsyncHandler(0);
}

s32 func_002D2180(void) {
    ThreadParam st;

    return func_002F82E0(func_002F82D0(), &st);
}

void func_002D21A8(ThreadParam *p) {
    for (;;) {
        func_002F8420(D_0078AC58[p->option]);
        if (D_0078AC60[p->option] != 0) {
            D_0078AC60[p->option]();
        }
    }
}

extern ThreadParam D_0078AC20[];
extern u8 D_00789C20[];
extern SemaParam D_0078AC68[];

void func_002D2210(void)
{
    ThreadParam *th;
    s32 i;

    for (i = 0; i < 1; i++) {
        D_0078AC68[i].initCount = 0;
        D_0078AC68[i].maxCount = 0x10000;
        D_0078AC68[i].option = i;
        D_0078AC58[i] = CreateSema(&D_0078AC68[i]);
        th = &D_0078AC20[i];
        th->entry = (void (*)(void *))func_002D21A8;
        th->stack = &D_00789C20[i * 0x1000];
        th->stackSize = 0x1000;
        th->gpReg = D_00584670;
        th->initPriority = 0x21;
        th->option = i;
        D_0078AC50[i] = func_002F81E0(th);
        func_002F8200(D_0078AC50[i], th);
    }
}

void func_002D2330(void) {
    D_0078AC88.maxCount = 0x10000;
    D_0078AC88.initCount = 0;
    D_0078AC88.option = 0;
    D_0078AC80 = CreateSema(&D_0078AC88);
}

extern ThreadParam D_00788B30[];
extern u8 D_00785B30[];
extern SemaParam D_00788BD0[];

void func_002D2370(void)
{
    ThreadParam *th;
    s32 i;
    s32 j;

    TkSyncVDI();
    D_0078ACAC = -1;
    for (j = 0; j >= 0; j--) {
        D_0078AC60[j] = 0;
    }
    func_002D1E70();
    for (i = 0; i < 3; i++) {
        D_00788BD0[i].initCount = 0;
        D_00788BD0[i].maxCount = 0x10000;
        D_00788BD0[i].option = i;
        D_00788BC0[i] = CreateSema(&D_00788BD0[i]);
        th = &D_00788B30[i];
        th->entry = (void (*)(void *))func_002D2060;
        th->stack = &D_00785B30[i * 0x1000];
        th->stackSize = 0x1000;
        th->gpReg = D_00584670;
        th->initPriority = 0x1F;
        th->option = i;
        D_0078ACA0[i] = func_002F81E0(th);
        func_002F8200(D_0078ACA0[i], th);
    }
    func_002D2210();
    func_002D2330();
    TkSyncVEI();
    TkSetVsyncHandler(func_002D3E78);
}


void func_002D24F8(void)
{
    s32 i;
    s32 j;
    s32 tid;

    TkSyncVDI();
    for (i = 0; i < 3; i++) {
        tid = func_002D1F18(i);
        func_002F8230(tid);
        func_002F81F0(tid);
        func_002F83F0(D_00788BC0[i]);
    }
    func_002F83F0(D_0078AC80);
    for (j = 0; j < 1; j++) {
        func_002F83F0(D_0078AC58[j]);
        func_002F8230(D_0078AC50[j]);
        func_002F81F0(D_0078AC50[j]);
    }
    TkSyncVEI();
    TkSetVsyncHandler(0);
}
