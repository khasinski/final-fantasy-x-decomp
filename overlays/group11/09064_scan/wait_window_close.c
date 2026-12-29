#include "common.h"

extern int g_libra_window_state;
extern int g_libra_window_closed;
extern short TOBtlLibraGetState(void);

int scan_poll_libra_window_close(void)
{
    int r = TOBtlLibraGetState();
    g_libra_window_state = r;
    if (r == 5) {
        g_libra_window_closed = 1;
        return 0;
    }
    return 1;
}
