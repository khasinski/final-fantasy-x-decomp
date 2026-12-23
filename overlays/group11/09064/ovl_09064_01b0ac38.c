#include "common.h"

extern int D_01B0A7B4;
extern int D_01B00350;
extern short TOBtlLibraGetState(void);

int scan_poll_libra_window_close(void)
{
    int r = TOBtlLibraGetState();
    D_01B0A7B4 = r;
    if (r == 5) {
        D_01B00350 = 1;
        return 0;
    }
    return 1;
}
