#include "iopsound.h"

#if IOP_SOUND_VERSION == 0x136
extern s32 func_00DAC4(s32, s32 *);
#else
extern s32 func_00DAC4(void);
#endif

extern u8 *D_018754;
extern u8 *D_0192F0;
extern u8 D_06D2B0[];

#include "types/StreamCh.h"

typedef struct {
    s32 f0;
    u8 pad4[12];
    s32 f10;
    void *f14;
} DmaState;

void func_00D3A0(s32 ch, s32 add_off, s32 base) {
    StreamCh *s = (StreamCh *)D_018754;
    DmaState *st;
    s32 flags;
    u16 sw;
    u8 vidx;
    u8 *vp;
#if IOP_SOUND_VERSION == 0x136
    u8 *dma;
#endif

    if (ch != 0) {
        s++;
    }
    if (s->f1C == 0) {
        return;
    }
#if IOP_SOUND_VERSION == 0x136
    dma = D_06D2B0;
    s->f4 += add_off;
    st = (DmaState *)(dma + ch * 20);
#else
    s->f4 += add_off;
    st = (DmaState *)(D_06D2B0 + ch * 20);
#endif
    st->f14 = (void *)func_00DAC4;
#if IOP_SOUND_VERSION == 0x136
    base += 0xa0;
#endif
    if (s->f28 < 2) {
        st->f10 = 1;
    }
#if IOP_SOUND_VERSION == 0x136
    imp_libsd_9((u16)(ch | 0x1f00), base);
#endif
    if (s->f18 & 0x100) {
        flags = 0x3c00;
        sw = (u16)(ch | 0x1800);
        imp_libsd_7(sw, imp_libsd_8(sw) | s->f1C);
        sw = (u16)(ch | 0x1a00);
        imp_libsd_7(sw, imp_libsd_8(sw) | s->f1C);
        sw = (u16)(ch | 0x1900);
        imp_libsd_7(sw, imp_libsd_8(sw) | s->f1C);
        sw = (u16)(ch | 0x1b00);
        imp_libsd_7(sw, imp_libsd_8(sw) | s->f1C);
    } else {
        flags = 0x0c00;
        sw = (u16)(ch | 0x1800);
        imp_libsd_7(sw, imp_libsd_8(sw) | s->f1C);
        sw = (u16)(ch | 0x1a00);
        imp_libsd_7(sw, imp_libsd_8(sw) | s->f1C);
        sw = (u16)(ch | 0x1900);
        imp_libsd_7(sw, imp_libsd_8(sw) & ~s->f1C);
        sw = (u16)(ch | 0x1b00);
        imp_libsd_7(sw, imp_libsd_8(sw) & ~s->f1C);
    }
    sw = (u16)(ch | 0x1400);
    imp_libsd_7(sw, imp_libsd_8(sw) & ~s->f1C);
    sw = (u16)(ch | 0x1300);
    imp_libsd_7(sw, imp_libsd_8(sw) & ~s->f1C);

    vidx = *(u8 *)(s->f0 + IOP_TRACK_TAIL(311));
    vp = (u8 *)((u32)(vidx * 116) + (u32)D_0192F0);
    *(s32 *)(vp + 76) = flags;
    *(s32 *)(vp + 192) = flags;
    imp_libsd_7((u16)(ch | 0x1500), s->f1C);
#if IOP_SOUND_VERSION == 0x136
    imp_libsd_11((u16)(ch | 4), 1);
#endif
}
