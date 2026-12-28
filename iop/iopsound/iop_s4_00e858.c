#include "iopsound.h"
#include "sound_transfer.h"
#include "sound_log.h"

extern char streamStatusFormat[];
extern char D_016444[];

extern void func_00EFBC(s32, s32);
extern void func_00FDF4(s32, void *, s32);

extern volatile s32 D_018F80;
#if IOP_SOUND_VERSION == 0x136
#define D_018F84 D_018F80
#else
extern volatile s32 D_018F84;
#endif
extern u32 D_018F94;
extern s32 D_06D2A0;

void func_00E858(void) {
    s32 st;

    st = imp_libsd_20(((D_018F94 >> 1) ^ 1) & 1, 0);
    func_00EFBC(4, D_018F80);
    func_00EFBC(8, D_06D2A0 >> 12);
    func_00EFBC(9, st);
#if IOP_SOUND_VERSION == 0x136
    IOP_LOG(streamStatusFormat, D_016444, D_018F80 & 1);
#endif
}

s32 func_00E8C4(void) {
    D_018F84--;
    if (D_018F84 == 0) {
        IOP_BLOCK_TRANSFER(0, 2, NULL, 0, 0);
        IOP_TRANSFER_HANDLER(0, IOP_EMPTY_HANDLER, 0);
    }
    return D_018F84;
}

s32 func_00E930(void) {
#if IOP_SOUND_VERSION == 0x136
    D_018F80++;
#else
    s32 st;

    st = imp_libsd_20(((D_018F94 >> 1) ^ 1) & 1, 0);
    D_018F80 &= ~1;
    D_018F80 |= st >> 24;
#endif
    func_00E858();
    return D_018F80;
}
