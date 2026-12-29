#include "common.h"

void TkFlushSyncH(int);
int TkGetSyncH(int);

int effect_sync_h_flush_get(void)
{
    TkFlushSyncH(2);
    return TkGetSyncH(2);
}
