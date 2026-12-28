#include "iopsound.h"

#if IOP_SOUND_VERSION <= 0x20d
extern void func_00DEE4(s32, s32);
#else
extern s32 D_06D240;
extern s32 D_06D244;
extern s32 D_06D248;
#endif

s32 func_012580(s32 *arg) {
#if IOP_SOUND_VERSION <= 0x20d
    func_00DEE4(arg[0], arg[1]);
#else
    D_06D244 = arg[0];
    D_06D248 = arg[1];
    imp_thsemap_7(D_06D240);
#endif
    return 0;
}
