/* Shared 09053-family helper (TU rank 154, 165 containers): countdown then MsEffectTerminate. */
#include "shared/target/effect_targets.h"

extern int g_effect_id;
void MsEffectTerminate(int id);

void effect_task_terminate_after_delay(P8Task *task)
{
    if (task->arg.value > 0) {
        task->arg.value--;
        return;
    }
    MsEffectTerminate(g_effect_id);
}
