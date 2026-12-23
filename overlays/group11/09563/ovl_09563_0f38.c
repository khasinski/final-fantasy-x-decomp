/* Overlay 09559: control, actor and pool helpers. */
#include "common.h"

int effect_sync_h_flush_get(void);
void TkRestartSyncH(int);

int scene_sync_h_restart(void)
{
    int result = effect_sync_h_flush_get();
    TkRestartSyncH(2);
    return result;
}
