#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_image.h"

#include "ovl_resident.h"
#include "externs.h"

extern void *g_framebuffer_save_buf;

extern int sceGsSetDefLoadImage(GsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(GsLoadImage *, void *);

void effect_framebuffer_restore(void) {
    GsLoadImage img;
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&img, 0x1A00, 8, 10, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecLoadImage(&img, g_framebuffer_save_buf);
    sceGsSyncPath(0, 0);

    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000002;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008001ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = 0;
    p->ul64[1] = 0x3FULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000005;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008004ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = 0x0003000DULL;
    p->ul64[1] = 0x47ULL;
    p++;

    p->ul64[0] = 0x067C007FC00AULL;
    p->ul64[1] = 0x8ULL;
    p++;

    p->ul64[0] = 0x000664A21A00ULL;
    p->ul64[1] = 0x6ULL;
    p++;

    p->ul64[0] = 0x0000008000008080ULL;
    p->ul64[1] = 0x3BULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000007;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x608B400000008001ULL;
    p->ul64[1] = 0x00E53531ULL;
    p++;

    p->ui32[0] = 0x80;
    p->ui32[1] = 0x80;
    p->ui32[2] = 0x80;
    p->ui32[3] = 0x80;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p++;

    p->ui32[0] = 0x6FF8;
    p->ui32[1] = 0x72F8;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = 0x2000;
    p->ui32[1] = 0x1A00;
    p++;

    p->ui32[0] = 0x8FF8;
    p->ui32[1] = 0x8CF8;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ul64[0] = g_GsEnvInitPacket[12];
    p->ul64[1] = 0x47ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
