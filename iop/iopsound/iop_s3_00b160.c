#include "iopsound.h"
#include "sound_log.h"

#if IOP_SOUND_VERSION == 0x212 || IOP_SOUND_VERSION == 0x20d
extern char battleCallbackFormat[];
extern void soundPrintDmaStatus(void);
#endif

extern volatile u32 D_05A050;
extern volatile s32 D_018718;

extern void func_00FDF4(s32, void *, s32);

s32 func_00B160(s32 ch) {
#if IOP_SOUND_VERSION != 0x136
    func_00FDF4(ch, NULL, 0);
#endif
#if IOP_SOUND_VERSION == 0x20b
    D_05A050--;
#else
    D_05A050 &= ~(1 << ch);
#if IOP_SOUND_VERSION == 0x136
    func_00FDF4(ch, NULL, 0);
#endif
#endif
#if IOP_SOUND_VERSION == 0x212 || IOP_SOUND_VERSION == 0x20d
    IOP_STREAM_LOG(battleCallbackFormat, ch, D_05A050);
    soundPrintDmaStatus();
#endif
    if (D_05A050 == 0) {
        D_018718++;
    }
    return D_018718;
}
