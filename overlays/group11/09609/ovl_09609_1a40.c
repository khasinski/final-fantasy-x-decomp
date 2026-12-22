#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
#include "externs.h"
typedef unsigned long u64;

extern u64 g_GsEnvTestEntry;

extern void effect_framebuffer_capture(void);
extern void effect_framebuffer_restore(void);
extern void TOBtlDrawWakkaLimitWindow(void);

void reels_limit_window_draw(void *arg0, void *arg1) {
    s32 y2;
    DmaChannel *ch;
    Qword *p;
    s32 a;
    s32 x0, x1, y0;

    if (D_01B0E1A4 == 0) {
        effect_framebuffer_capture();
        Sg_SetPause(1);
        D_01B0E1A4 = 1;
    }

    effect_framebuffer_restore();
    func_002DA610(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000003;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008002ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = 0x3000DULL;
    p->d[1] = 0x47ULL;
    p++;

    p->d[0] = 0x0000008000000044ULL;
    p->d[1] = 0x42ULL;
    p++;

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);

    {
        s32 d = 10;
        a = ((d - D_01B0E19C) * 64) / d;
    }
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

    x0 = 0x6FF8;
    y0 = 0x72F8;
    x1 = 0x8FF8;

    p->w[0] = x0;
    p->w[1] = y0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    {
        y2 = 0x8CF8;
        p->w[0] = x1;
        p->w[1] = y2;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;
    }

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);

    {
        s32 d = 10;
        a = ((d - D_01B0E19C) * 128) / d;
    }
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000011;
    p++;

    p->q = 0;
    p->d[0] = 0x8026400000008002ULL;
    p->d[1] = 0x51515151ULL;
    p++;

    p->w[0] = 0;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = a;
    p++;

    p->w[0] = x0;
    p->w[1] = y0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->w[0] = 0;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = a;
    p++;

    p->w[0] = x1;
    p->w[1] = y0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->w[0] = 0;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    {
        y2 = 0x77F8;
        p->w[0] = x0;
        p->w[1] = y2;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;

        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;

        p->w[0] = x1;
        p->w[1] = y2;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;

        y2 = 0x8CF8;

        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;

        y0 = 0x87F8;
        p->w[0] = x0;
        p->w[1] = y0;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;

        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;

        p->w[0] = x1;
        p->w[1] = y0;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;

        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0;
        p->w[3] = a;
        p++;

        p->w[0] = x0;
        p->w[1] = y2;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;

        p->w[0] = 0;
        p->w[1] = 0;
        p->w[2] = 0;
        p->w[3] = a;
        p++;

        p->w[0] = x1;
        p->w[1] = y2;
        p->w[2] = 0;
        p->w[3] = 0;
        p++;
    }

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = *(volatile u64 *)&g_GsEnvTestEntry; /* DEBT(FAKE): volatile read steers load order */
    p->d[1] = 0x47ULL;
    p++;

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);

    if (D_01B0E1A8 == 1) {
        TOBtlDrawWakkaLimitWindow();
        func_002DA610(0, 0);
    }
}
