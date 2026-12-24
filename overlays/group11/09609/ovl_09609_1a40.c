#include "common.h"
#include "ffx/dma_channel.h"

#include "ffx/gs_image.h"
#include "ovl_resident.h"
#include "externs.h"

extern Qword g_GsEnvTestEntry;

extern void effect_framebuffer_capture(void);
extern void effect_framebuffer_restore(void);
extern void TOBtlDrawWakkaLimitWindow(void);

void reels_limit_window_draw(void *unused1, void *unused2) {
    s32 y2;
    DmaChannel *ch;
    Qword *p;
    s32 a;
    s32 x0, x1, y0;

    if (g_framebuffer_captured == 0) {
        effect_framebuffer_capture();
        Sg_SetPause(1);
        g_framebuffer_captured = 1;
    }

    effect_framebuffer_restore();
    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000003;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008002ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = 0x3000DULL;
    p->ul64[1] = 0x47ULL;
    p++;

    p->ul64[0] = 0x0000008000000044ULL;
    p->ul64[1] = 0x42ULL;
    p++;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    {
        s32 d = 10;
        a = ((d - g_limit_fade_timer) * 64) / d;
    }
    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000004;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x3023400000008001ULL;
    p->ul64[1] = 0x551ULL;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = a;
    p++;

    x0 = 0x6FF8;
    y0 = 0x72F8;
    x1 = 0x8FF8;

    p->ui32[0] = x0;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    {
        y2 = 0x8CF8;
        p->ui32[0] = x1;
        p->ui32[1] = y2;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;
    }

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    {
        s32 d = 10;
        a = ((d - g_limit_fade_timer) * 128) / d;
    }
    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000011;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x8026400000008002ULL;
    p->ul64[1] = 0x51515151ULL;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = a;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = a;
    p++;

    p->ui32[0] = x1;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    {
        y2 = 0x77F8;
        p->ui32[0] = x0;
        p->ui32[1] = y2;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;

        p->ui32[0] = 0;
        p->ui32[1] = 0;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;

        p->ui32[0] = x1;
        p->ui32[1] = y2;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;

        y2 = 0x8CF8;

        p->ui32[0] = 0;
        p->ui32[1] = 0;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;

        y0 = 0x87F8;
        p->ui32[0] = x0;
        p->ui32[1] = y0;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;

        p->ui32[0] = 0;
        p->ui32[1] = 0;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;

        p->ui32[0] = x1;
        p->ui32[1] = y0;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;

        p->ui32[0] = 0;
        p->ui32[1] = 0;
        p->ui32[2] = 0;
        p->ui32[3] = a;
        p++;

        p->ui32[0] = x0;
        p->ui32[1] = y2;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;

        p->ui32[0] = 0;
        p->ui32[1] = 0;
        p->ui32[2] = 0;
        p->ui32[3] = a;
        p++;

        p->ui32[0] = x1;
        p->ui32[1] = y2;
        p->ui32[2] = 0;
        p->ui32[3] = 0;
        p++;
    }

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000002;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008001ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = g_GsEnvTestEntry.ul64[0];
    p->ul64[1] = 0x47ULL;
    p++;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    if (g_limit_window_visible == 1) {
        TOBtlDrawWakkaLimitWindow();
        sceGsSyncPath(0, 0);
    }
}
