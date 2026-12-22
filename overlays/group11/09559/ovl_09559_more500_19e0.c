#include "common.h"

void TkFlushSyncH(int);
int TkGetSyncH(int);

int func_01B019E0(void)
{
    TkFlushSyncH(2);
    return TkGetSyncH(2);
}
