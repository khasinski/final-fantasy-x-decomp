#include "iopsound.h"
#include "sound_transfer.h"

#if IOP_SOUND_VERSION == 0x136
extern volatile s32 D_018F80;
#else
extern s32 D_018F80;
#endif
extern volatile s32 D_018F84;
extern s32 D_018F90;
extern s32 D_018F94;
extern s32 D_019300[2];
extern s32 D_01934C;
extern s32 D_019350;
extern u8 D_017700[];
extern u8 D_06D3F0[];

extern void func_00FDF4(s32, void *, s32);
extern s32 func_00E8C4(void);
extern void func_00EFBC(s32, s32);
extern void func_00E858(void);

#if IOP_SOUND_VERSION == 0x136
s32 func_00E9A0(void) {
#else
s32 func_00E9A0(s32 keep) {
#endif
    if (D_018F90 != 0) {
        imp_libsd_5(0x0f81, 0);
        imp_libsd_5(0x1081, 0);
#if IOP_SOUND_VERSION == 0x136
        IOP_BLOCK_TRANSFER(0, 2, NULL, 0, 0);
        IOP_BLOCK_TRANSFER(1, 2, NULL, 0, 0);
        IOP_TRANSFER_HANDLER(0, 0, 0);
        IOP_TRANSFER_HANDLER(1, 0, 0);
        if (D_018F94 & 2) {
            D_018F80 = 2;
            IOP_TRANSFER_HANDLER(0, (void *)func_00E8C4, 0);
            IOP_BLOCK_TRANSFER(0, 16, D_017700, 2048, 0);
        }
#else
#if IOP_SOUND_SEPTEMBER
        D_019300[0] = IOP_BLOCK_TRANSFER(0, 2, NULL, 0, 0);
        D_019300[1] = IOP_BLOCK_TRANSFER(1, 2, NULL, 0, 0);
        IOP_TRANSFER_HANDLER(0, IOP_EMPTY_HANDLER, 0);
        IOP_TRANSFER_HANDLER(1, IOP_EMPTY_HANDLER, 0);
#else
        IOP_TRANSFER_HANDLER(0, IOP_EMPTY_HANDLER, 0);
        IOP_TRANSFER_HANDLER(1, IOP_EMPTY_HANDLER, 0);
        D_019300[0] = IOP_BLOCK_TRANSFER(0, 2, NULL, 0, 0);
        D_019300[1] = IOP_BLOCK_TRANSFER(1, 2, NULL, 0, 0);
#endif
        D_019300[0] -= (s32)D_06D3F0 + D_01934C;
        D_019300[1] -= (s32)D_06D3F0;
        D_019300[0] &= ~0x3ff;
        D_019300[1] &= ~0x3ff;
        if (D_019300[0] >= D_01934C * 3) {
            D_019300[0] = 0;
        }
        if (D_019300[1] >= D_01934C) {
            D_019300[1] = 0;
        }
        D_019300[0] += (s32)D_06D3F0 + D_01934C;
        D_019300[1] += (s32)D_06D3F0;
        if (D_018F94 & 2) {
            D_018F84 = 2;
            IOP_TRANSFER_HANDLER(0, (void *)func_00E8C4, 0);
            IOP_BLOCK_TRANSFER(0, 16, D_017700, 2048, 0);
            D_018F80 = ((s8 *)D_019300)[3];
        } else {
            D_018F80 = D_019300[1] >> 24;
        }
#endif
        func_00EFBC(4, 0);
        D_019350 &= ~12;
    }
    D_018F90 = 0;
#if IOP_SOUND_VERSION == 0x136
    D_018F80 = 0;
    func_00F084(23);
#else
    func_00F084(23);
    if (keep == 0) {
        D_018F80 = 0;
    }
    func_00E858();
#endif
    return D_019350;
}
