#include "iopsound.h"

#if IOP_SOUND_VERSION <= 0x20d
extern void func_00E6D0(s32, s32, s32);
#else
extern s32 D_06D25C;
extern s32 D_06D260;
extern s32 D_06D264;
extern s32 D_06D268;
#endif

s32 func_012AC8(s32 *arg) {
#if IOP_SOUND_VERSION <= 0x20d
    func_00E6D0(arg[0], arg[1], arg[2]);
#else
    D_06D260 = arg[0];
    D_06D264 = arg[1];
    D_06D268 = arg[2];
    imp_thsemap_7(D_06D25C);
#endif
    return 0;
}
