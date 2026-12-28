#include "iopsound.h"

extern void (*D_06D220[])(s32, void *);
extern void *D_06D228[];
extern s32 D_06D230[];

#include "sound_log.h"

#if IOP_SOUND_VERSION == 0x212 || IOP_SOUND_VERSION == 0x20d
extern char dmaStatusFormat[];

void soundPrintDmaStatus(void) {
    IOP_STREAM_LOG(dmaStatusFormat, D_06D230[0], D_06D220[0], D_06D228[0],
                  D_06D230[1], D_06D220[1], D_06D228[1]);
}
#endif

s32 func_00FBD0(s32 ch) {
    ch &= 1;
    D_06D230[ch] = 0;
    if (D_06D220[ch] != NULL) {
        D_06D220[ch](ch, D_06D228[ch]);
    }
    return ch;
}
