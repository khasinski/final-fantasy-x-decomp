#include "common.h"

extern u8 *g_target_ids;
extern void TOBtlInitLibraWindow(void);
extern void TOBtlOpenLibraWindow(int);

int scan_open_libra_window(void)
{
    TOBtlInitLibraWindow();
    TOBtlOpenLibraWindow(*g_target_ids);
    return 1;
}
