#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
typedef unsigned long u64;

extern void effect_get_fog_params(s32 *, s32 *);

void effect_gs_setup_shards_fog(void) {
    s32 fogParams[4];
    s32 fogColor[4];
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    effect_get_fog_params(fogParams, fogColor);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000006;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008005ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = 0x5000DULL;
    p->d[1] = 0x47ULL;
    p++;

    p->d[0] = 0x21ULL;
    p->d[1] = 0x14ULL;
    p++;

    p->d[0] = 0x0000000131000108ULL;
    p->d[1] = 0x4EULL;
    p++;

    p->d[0] = 0ULL;
    p->d[1] = 0x08ULL;
    p++;

    p->d[0] = (u64)fogColor[0] | ((u64)fogColor[1] << 8) | ((u64)fogColor[2] << 16);
    p->d[1] = 0x3DULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
