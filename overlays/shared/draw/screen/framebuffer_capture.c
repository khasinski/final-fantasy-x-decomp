#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_image.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/overdrive/overdrive_gs_globals.h"

extern void *g_framebuffer_save_buf;


void effect_framebuffer_capture(void) {
    GsStoreImage img;
    s32 info;
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x7000000C;
    p++;

    Sg_GetDBuffDC(&info);
    {
        s32 field = info;
        s32 tbp;

        p->ul128 = 0;
        p->ul64[0] = 0xB08B400000008001ULL;
        p->ul64[1] = 0x0EEE535136EEULL;
        p++;

        p->ul64[0] = 0x0A0800D0ULL;
        p->ul64[1] = GS_REG_FRAME_1;
        p++;

        p->ul64[0] = 0x0003000DULL;
        p->ul64[1] = GS_REG_TEST_1;
        p++;

        if (field & 1) {
            tbp = 0;
        } else {
            tbp = 0xD00;
        }
        p->ul64[0] = (u64)(tbp | (8 << 14) | (9 << 26)) | ((u64)9 << 30);
        p++;
    }

    p->ui32[0] = 0;
    p->ui32[1] = 0;
    p++;

    p->ui32[0] = 0x80;
    p->ui32[1] = 0x80;
    p->ui32[2] = 0x80;
    p->ui32[3] = 0x80;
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

    p->ul64[0] = 0;
    p->ul64[1] = GS_REG_TEXFLUSH;
    p++;

    p->ul64[0] = g_GsEnvInitPacket[4];
    p->ul64[1] = GS_REG_FRAME_1;
    p++;

    p->ul64[0] = g_GsEnvInitPacket[12];
    p->ul64[1] = GS_REG_TEST_1;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
    sceGsSetDefStoreImage(&img, 0x1A00, 8, 10, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(&img, g_framebuffer_save_buf);
    sceGsSyncPath(0, 0);
}
