#include "common.h"

typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef union Qw3970 {
    u128 q;
    u64 d[2];
    u32 w[4];
} Qw3970;

extern void effect_get_fog_params(void *, void *);
extern void func_002da610(s32, s32);
extern void *func_002db6d8(s32);
extern void func_002dba28(void *, void *);

void effect_gs_restore_zbuf_clamp_fog(void)
{
    s32 a[4];
    s32 col[4];
    void *ch;
    Qw3970 *p;

    effect_get_fog_params(a, col);
    func_002da610(0, 0);
    ch = func_002db6d8(2);

    p = (Qw3970 *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000004;

    p = (Qw3970 *)0x70000010;
    p->q = 0;
    p->d[0] = 0x1000000000008003ULL;
    p->d[1] = 14;

    p = (Qw3970 *)0x70000020;
    p->d[0] = 0x31000108ULL;
    p->d[1] = 78;

    p = (Qw3970 *)0x70000030;
    p->d[0] = 5;
    p->d[1] = 8;

    p = (Qw3970 *)0x70000040;
    p->d[0] = (u64)col[0] | ((u64)col[1] << 8) | ((u64)col[2] << 16);
    p->d[1] = 61;

    func_002dba28(ch, (void *)0xF0000000);
    func_002da610(0, 0);
}
