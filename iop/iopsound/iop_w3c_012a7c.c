#include "iopsound.h"

#if IOP_SOUND_VERSION <= 0x20d
extern void func_00E54C(s32, s32, s32);
#else
extern s32 D_06D24C;
extern s32 D_06D250;
extern s32 D_06D254;
extern s32 D_06D258;
#endif

s32 func_012A7C(s32 *arg) {
#if IOP_SOUND_VERSION <= 0x20d
    func_00E54C(arg[0], arg[1], arg[2]);
#else
    D_06D250 = arg[0];
    D_06D254 = arg[1];
    D_06D258 = arg[2];
    imp_thsemap_7(D_06D24C);
#endif
    return 0;
}
