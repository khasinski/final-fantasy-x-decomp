#include "common.h"
#include "ffx/dma_channel.h"

#include "ffx/gs_image.h"
#include "ovl_resident.h"

extern void reels_slot_draw_frame_border(s32, s32, s32, s32, s32, s32, s32);

void reels_slot_draw_reel_shade(s32 x, s32 y) {
    DmaChannel *ch;
    Qword *p;
    s32 x0, x1;
    s32 y0, y1;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000013;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008001ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = 0x0000008000000044ULL;
    p->ul64[1] = 0x42ULL;
    p++;

    y0 = ((y + 0x730) << 4) - 8;

    p->ul128 = 0;
    p->ul64[0] = 0x8026400000008002ULL;
    p->ul64[1] = 0x51515151ULL;
    p++;

    x0 = (x << 4) + 0x6FF8;
    x1 = ((x + 0x37) << 4) + 0x6FF8;
    y1 = ((y + 0x3C) << 4) + 0x72F8;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = 0x70;
    p++;

    p->ui32[1] = y0;
    p->ui32[0] = x0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = 0x70;
    p++;

    p->ui32[1] = y0;
    p->ui32[0] = x1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[1] = y1;
    p->ui32[0] = x0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[1] = y1;
    p->ui32[0] = x1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    y0 = (y << 4) + 0x75D8;
    y1 = ((y + 0x6A) << 4) + 0x72F8;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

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
    p->ui32[3] = 0x70;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p->ui32[2] = 0;
    p->ui32[3] = 0x70;
    p++;

    p->ui32[0] = x1;
    p->ui32[1] = y1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
    reels_slot_draw_frame_border(x, y, 0x37, 0x69, 0xC0, 0x50, 0x80);
}
