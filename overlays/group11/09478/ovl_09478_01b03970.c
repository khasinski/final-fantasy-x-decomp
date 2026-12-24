#include "common.h"

#include "ovl_qword.h"

typedef unsigned long u64;

extern void effect_get_fog_params(void *, void *);
extern void sceGsSyncPath(s32, s32);
extern void *sceDmaGetChan(s32);
extern void sceDmaSend(void *, void *);

void effect_gs_restore_zbuf_clamp_fog(void)
{
    s32 fogParams[4];
    s32 fogColor[4];
    void *ch;
    Qword *p;

    effect_get_fog_params(fogParams, fogColor);
    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000004;

    p = (Qword *)0x70000010;
    p->q = 0;
    p->d[0] = 0x1000000000008003ULL;
    p->d[1] = 14;

    p = (Qword *)0x70000020;
    p->d[0] = 0x31000108ULL;
    p->d[1] = 78;

    p = (Qword *)0x70000030;
    p->d[0] = 5;
    p->d[1] = 8;

    p = (Qword *)0x70000040;
    p->d[0] = (u64)fogColor[0] | ((u64)fogColor[1] << 8) | ((u64)fogColor[2] << 16);
    p->d[1] = 61;

    sceDmaSend(ch, (void *)0xF0000000);
    sceGsSyncPath(0, 0);
}
