#include "common.h"
#include "ffx/gs_image.h"
#include "shared/draw/packet/resident_packet.h"

#include "shared/battle/overdrive/overdrive_gs_globals.h"

extern void *g_framebuffer_save_buf;

/* Copies the front frame buffer to 0x1A00 in the memory of the GS, then stores that picture in main memory. */
void effect_framebuffer_capture(void) {
    GsStoreImage img;
    s32 info;
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    PACKET_DMA_TAG(p, 12);

    Sg_GetDBuffDC(&info);
    {
        s32 field = info;

        PACKET_COPY_SCREEN(p, field, g_GsEnvInitPacket);
    }

    PACKET_SEND(ch);
    sceGsSetDefStoreImage(&img, 0x1A00, 8, SCE_GS_PSMCT16S, 0, 0, 512, 416);
    FlushCache(0);
    sceGsExecStoreImage(&img, g_framebuffer_save_buf);
    sceGsSyncPath(0, 0);
}
