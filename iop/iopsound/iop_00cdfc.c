#include "iopsound.h"

extern u32 D_018714;
extern s16 D_018D70[];

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x28 - 0x18];
    u32 f28;
    u8 pad2C[0x50 - 0x2C];
    s32 f50;
    u8 pad54[0x5C - 0x54];
    s32 f5C;
    u8 pad60[0x68 - 0x60];
    u16 f68;
    u8 pad6A[0x70 - 0x6A];
} StreamCh;

#if IOP_SOUND_VERSION == 0x136
void func_00CDFC(StreamCh *s, s32 voice, s32 mode, s32 addr, s32 loop_addr) {
    s32 vol, volL, volR, tmp;

    volR = 0;
    if (s->f28 < 2) {
        loop_addr = 0x5030;
    }
#else
void func_00CDFC(StreamCh *s, s32 voice, s32 mode, s32 addr) {
    s32 vol, volL, volR, loop_addr, tmp;

    volR = 0;
    loop_addr = 0x5030;
    if (s->f28 >= 2) {
        loop_addr = addr;
    }
#endif

    vol = 128;
    if (s->f14 != 0) {
        vol = s->f14;
    }
    volL = s->f50 >> 12;
    vol *= volL;
    vol >>= 7;

    if (D_018714 & 4) {
        vol = (vol * D_018D70[128]) >> 8;
        volL = vol;
        volR = vol;
    } else if (mode == 1) {
        volL = vol;
    } else if (mode == 2) {
        volL = 0;
        volR = vol;
    } else {
        tmp = (s->f5C >> 12) & 0xFF;
        volL = (u32)(vol * D_018D70[tmp]) >> 8;
        volR = (u32)(vol * D_018D70[tmp ^ 0xFF]) >> 8;
    }

    tmp = voice;
    voice <<= 1;
    if (tmp < 0) {
        voice |= 1;
    }

    imp_libsd_5((u16)voice, (u16)volL);
    imp_libsd_5((u16)(voice | 0x0100), (u16)volR);
    imp_libsd_5((u16)(voice | 0x0200), s->f68);
    imp_libsd_9((u16)(voice | 0x2040), addr);
    imp_libsd_9((u16)(voice | 0x2140), loop_addr);
    imp_libsd_5((u16)(voice | 0x0300), 0x00FF);
    imp_libsd_5((u16)(voice | 0x0400), 0x1FC8);
}
