#include "common.h"
#include "shared/draw/packet/packet_state.h"


extern int TkGetControlerHist(s32, s32, s32);
extern u16 TkGetControlerReptHist(s32, s32, s32);
extern u16 TkGetControlerTrigHist(s32, s32, s32);
extern s32 TkGetLastSyncVCounter(void);

void effect_controller_poll_history(void) {
    s32 i;
    s32 j;
    s32 n;

    n = TkGetLastSyncVCounter();
    for (i = 0; i < 2; i++) {
        u16 a = 0;
        u16 b = 0;
        u16 c = 0;

        for (j = 1 - n; j <= 0; j++) {
            a |= TkGetControlerHist(i, 0, j);
            b |= TkGetControlerReptHist(i, 0, j);
            c |= TkGetControlerTrigHist(i, 0, j);
        }
        g_pad_held[i] = a;
        g_pad_rept[i] = b;
        g_pad_trig[i] = c;
    }
}
