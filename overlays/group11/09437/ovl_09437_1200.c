#include "common.h"
#include "ffx/dma_channel.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
#include "externs.h"
typedef unsigned long u64;

typedef struct {
    u8 pad0[0x60];
} GsLoadImage_09437;

extern void *g_framebuffer_save_buf;

extern int sceGsSetDefLoadImage(GsLoadImage_09437 *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(GsLoadImage_09437 *, void *);

void effect_framebuffer_restore(void) {
    GsLoadImage_09437 img;
    DmaChannel *ch;
    Qword *p;

    func_002DA610(0, 0);
    sceGsSetDefLoadImage(&img, 0x1A00, 8, 10, 0, 0, 0x200, 0x1A0);
    FlushCache(0);
    sceGsExecLoadImage(&img, g_framebuffer_save_buf);
    func_002DA610(0, 0);

    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008001ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = 0;
    p->d[1] = 0x3FULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000005;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008004ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = 0x0003000DULL;
    p->d[1] = 0x47ULL;
    p++;

    p->d[0] = 0x067C007FC00AULL;
    p->d[1] = 0x8ULL;
    p++;

    p->d[0] = 0x000664A21A00ULL;
    p->d[1] = 0x6ULL;
    p++;

    p->d[0] = 0x0000008000008080ULL;
    p->d[1] = 0x3BULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000007;
    p++;

    p->q = 0;
    p->d[0] = 0x608B400000008001ULL;
    p->d[1] = 0x00E53531ULL;
    p++;

    p->w[0] = 0x80;
    p->w[1] = 0x80;
    p->w[2] = 0x80;
    p->w[3] = 0x80;
    p++;

    p->w[0] = 0;
    p->w[1] = 0;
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

    p->d[0] = g_GsEnvInitPacket[12];
    p->d[1] = 0x47ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    func_002DA610(0, 0);
}
