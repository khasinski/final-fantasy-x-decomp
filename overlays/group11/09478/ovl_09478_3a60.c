#include "common.h"

typedef unsigned long u64;

typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

extern u64 D_006F2CE0[];

extern void func_002DA610(s32, s32);
extern void *func_002DB6D8(s32);
extern void func_002DBA28(void *, void *);

void func_01B03A60(void) {
    void *ch;
    Qword *p;

    func_002DA610(0, 0);
    ch = func_002DB6D8(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = D_006F2CE0[6];
    p->d[1] = 0x4EULL;

    func_002DBA28(ch, (void *)0xF0000000);
    func_002DA610(0, 0);
}
