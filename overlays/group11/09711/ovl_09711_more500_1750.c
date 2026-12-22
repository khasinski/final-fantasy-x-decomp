#include "common.h"

int func_01B01788(void);
void TkRestartSyncH(int);

int func_01B01750(void)
{
    int result = func_01B01788();
    TkRestartSyncH(2);
    return result;
}
