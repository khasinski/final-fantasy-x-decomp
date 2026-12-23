/* EE Battle-Effect Overlay: group 0x11, file 09439 (0x01B00FF8..0x01B01450)
 * Load base: 0x01B00000, .text: 0x01B00FF8..0x01B01450 (1 function)
 */
#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
#include "externs.h"
typedef unsigned long u64;

extern u64 g_GsEnvTestEntry[];

void effect_framebuffer_capture(void);
void effect_framebuffer_restore(void);

void effect_limit_overlay_draw(void *arg0, void *arg1)
{
    u32 yc;
    DmaChannel *ch;
    Qword *p;
    int n;
    int a;
    u32 y;

    if (g_framebuffer_captured == 0) {
        effect_framebuffer_capture();
        Sg_SetPause(1);
        g_framebuffer_captured = 1;
    }

    effect_framebuffer_restore();
    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);
    n = 10;
    y = 0x72F8;

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 0xEULL;
    p++;
    p->d[0] = 0x0003000DULL;
    p->d[1] = 0x47ULL;
    p++;
    p->d[0] = 0x0000008000000044ULL;
    p->d[1] = 0x42ULL;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    a = ((n - g_limit_fade_timer) << 6) / n;
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000004;
    p++;
    p->q = 0;
    p->d[0] = 0x3023400000008001ULL;
    p->d[1] = 0x551ULL;
    p++;
    p->w[0] = 0;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = a;
    p++;
    p->w[0] = 0x6FF8;
    p->w[1] = y;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;
    {
        yc = 0x8CF8;
        p->w[0] = 0x8FF8;
        p->w[1] = yc;
        p->w[2] = 0;
        p->w[3] = 0;
    }
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    a = ((10 - g_limit_fade_timer) << 7) / 10;
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000011;
    p++;
    p->q = 0;
    p->d[0] = 0x8026400000008002ULL;
    p->d[1] = 0x51515151ULL;
    p++;
    p->w[0] = 0; p->w[1] = 0; p->w[2] = 0; p->w[3] = a;
    p++;
    p->w[0] = 0x6FF8; p->w[1] = y; p->w[2] = 0; p->w[3] = 0;
    p++;
    p->w[0] = 0; p->w[1] = 0; p->w[2] = 0; p->w[3] = a;
    p++;
    p->w[0] = 0x8FF8; p->w[1] = y; p->w[2] = 0; p->w[3] = 0;
    y = 0x87F8;
    {
        yc = 0x77F8;
        p++;
        p->w[0] = 0; p->w[1] = 0; p->w[2] = 0; p->w[3] = 0;
        p++;
        p->w[0] = 0x6FF8; p->w[1] = yc; p->w[2] = 0; p->w[3] = 0;
        p++;
        p->w[0] = 0; p->w[1] = 0; p->w[2] = 0; p->w[3] = 0;
        p++;
        p->w[0] = 0x8FF8; p->w[1] = yc; p->w[2] = 0;
        yc = 0x8CF8;

        p->w[3] = 0;
        p++;
        p->w[0] = 0;  p->w[1] = 0;  p->w[2] = 0;  p->w[3] = 0;
        p++;
        p->w[0] = 0x6FF8;  p->w[1] = y; p->w[2] = 0; p->w[3] = 0;
        p++;
        p->w[0] = 0;  p->w[1] = 0;  p->w[2] = 0;  p->w[3] = 0;
        p++;
        p->w[0] = 0x8FF8;  p->w[1] = y; p->w[2] = 0; p->w[3] = 0;
        p++;
        p->w[0] = 0;  p->w[1] = 0;  p->w[2] = 0;  p->w[3] = a;
        p++;
        p->w[0] = 0x6FF8; p->w[1] = yc; p->w[2] = 0;  p->w[3] = 0;
        p++;
        p->w[0] = 0;  p->w[1] = 0;  p->w[2] = 0;  p->w[3] = a;
        p++;
        p->w[0] = 0x8FF8; p->w[1] = yc; p->w[2] = 0; p->w[3] = 0;
    }
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;
    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 0xEULL;
    p++;
    p->d[0] = g_GsEnvTestEntry[0];
    p->d[1] = 0x47ULL;
    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
