#include "iopsound.h"

#if IOP_SOUND_VERSION <= 0x20d
extern s32 func_00EB80(s32);
#else
extern s32 D_06D238;
extern s32 D_06D23C;
#endif

s32 func_0127B0(s32 *arg) {
#if IOP_SOUND_VERSION <= 0x20d
    func_00EB80(arg[0]);
#else
    D_06D23C = *arg;
    imp_thsemap_7(D_06D238);
#endif
    return 0;
}
