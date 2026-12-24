/* 09715/09757 GS scratchpad fade/sprite draw callback (512 B). */

#include "common.h"
#include "ffx/dma_channel.h"

typedef unsigned long u64;

#include "../../types/SprQword.h"
#include "ovl_resident.h"
#include "externs.h"

extern SprQword g_GsEnvTestEntry;

extern void particle_mgr_update(void *, void *);

void screen_overlay_draw_white_flash_cb(void *unused0, void *unused1)
{
    DmaChannel *ch;
    SprQword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (SprQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 0x0EULL;
    p++;
    p->d[0] = 0x0003000DULL;
    p->d[1] = 0x47ULL;
    p++;
    p->d[0] = 0x0000008000000044ULL;
    p->d[1] = 0x42ULL;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    p = (SprQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000004;
    p++;
    p->q = 0;
    p->d[0] = 0x3023400000008001ULL;
    p->d[1] = 0x551ULL;
    p++;
    p->w[0] = 255;
    p->w[1] = 255;
    p->w[2] = 255;
    p->w[3] = 128;
    p++;
    p->w[0] = 28664;
    p->w[1] = 29432;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;
    p->w[0] = 0x8FF8;
    p->w[1] = 0x8CF8;
    p->w[2] = 0;
    p->w[3] = 0;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    p = (SprQword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 0x0EULL;
    p++;
    p->d[0] = g_GsEnvTestEntry.d[0];
    p->d[1] = 0x47ULL;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);
}
