#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
#include "externs.h"
typedef unsigned long u64;

typedef struct {
    u8 pad0[0x70];
} GsLoadImage;

extern void *g_framebuffer_save_buf;

extern int sceGsSetDefStoreImage(GsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecStoreImage(GsLoadImage *, void *);

void effect_framebuffer_capture(void) {
    GsLoadImage img;
    s32 info;
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x7000000C;
    p++;

    Sg_GetDBuffDC(&info);
    {
        s32 field = info;
        s32 tbp;

        p->q = 0;
        p->d[0] = 0xB08B400000008001ULL;
        p->d[1] = 0x0EEE535136EEULL;
        p++;

        p->d[0] = 0x0A0800D0ULL;
        p->d[1] = 0x4CULL;
        p++;

        p->d[0] = 0x0003000DULL;
        p->d[1] = 0x47ULL;
        p++;

        if (field & 1) {
            tbp = 0;
        } else {
            tbp = 0xD00;
        }
        p->d[0] = (u64)(tbp | (8 << 14) | (9 << 26)) | ((u64)9 << 30);
        p++;
    }

    p->w[0] = 0;
    p->w[1] = 0;
    p++;

    p->w[0] = 0x80;
    p->w[1] = 0x80;
    p->w[2] = 0x80;
    p->w[3] = 0x80;
    p++;

    p->w[0] = 0x6FF8;
    p->w[1] = 0x72F8;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->w[0] = 0x2000;
    p->w[1] = 0x1A00;
    p++;

    p->w[0] = 0x8FF8;
    p->w[1] = 0x8CF8;
    p->w[2] = 0;
    p->w[3] = 0;
    p++;

    p->d[0] = 0;
    p->d[1] = 0x3FULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[4];
    p->d[1] = 0x4CULL;
    p++;

    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = 0x47ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
    sceGsSetDefStoreImage(&img, 0x1A00, 8, 10, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecStoreImage(&img, g_framebuffer_save_buf);
    sceGsSyncPath(0, 0);
}
