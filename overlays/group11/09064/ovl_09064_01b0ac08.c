#include "common.h"

extern u8 *D_01B00464;
extern void TOBtlInitLibraWindow(void);
extern void TOBtlOpenLibraWindow(int);

int scan_open_libra_window(void)
{
    TOBtlInitLibraWindow();
    TOBtlOpenLibraWindow(*D_01B00464);
    return 1;
}
