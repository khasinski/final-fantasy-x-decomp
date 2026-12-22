/* Overlay 09559: control, actor and pool helpers. */
#include "common.h"

int func_01B019E0(void);
void TkRestartSyncH(int);

int func_01B019A8(void)
{
    int result = func_01B019E0();
    TkRestartSyncH(2);
    return result;
}
