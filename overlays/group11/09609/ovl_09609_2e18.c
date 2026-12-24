#include "common.h"
#include "ffx/dma_channel.h"

#include "ffx/gs_image.h"
#include "ovl_resident.h"


void reels_slot_draw_frame_border(s32 x, s32 y, s32 w, s32 h, s32 outer_gray, s32 inner_gray, s32 a) {
    DmaChannel *ch;
    Qword *p;
    s32 bx, by;
    s32 x0, y0, x1, y1;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x7000000D;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x6021400000008002ULL;
    p->ul64[1] = 0x00555551ULL;
    p++;

    bx = x + 0x700;
    by = y + 0x730;
    x0 = (bx << 4) - 8;
    y0 = (by << 4) - 8;
    x1 = ((x + w) << 4) + 0x6FF8;
    y1 = ((y + h) << 4) + 0x72F8;

    p->ui32[0] = outer_gray;
    p->ui32[1] = outer_gray;
    p->ui32[2] = outer_gray;
    p->ui32[3] = a;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = x1;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = x1;
    p->ui32[1] = y1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    w--;
    h--;
    x0 = (x << 4) + 0x7008;
    y0 = (y << 4) + 0x7308;
    x1 = ((bx + w) << 4) - 8;
    y1 = ((by + h) << 4) - 8;

    p->ui32[0] = inner_gray;
    p->ui32[1] = inner_gray;
    p->ui32[2] = inner_gray;
    p->ui32[3] = a;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = x1;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = x1;
    p->ui32[1] = y1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
