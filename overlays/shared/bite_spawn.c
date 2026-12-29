/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B01680..0x01B017A0, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B01680..0x01B017A0 (1 function)
 */
#include "common.h"
#include "shared/battle/effect_api.h"
#include "shared/battle/resident_api.h"

extern P8Targets g_targets;

void hellbiter_bite_strike_task(P8Task *);

void hellbiter_spawn_bite_tasks(void)
{
    int n = g_targets.count - 3;
    int i;
    P8Task *t;

    for (i = 0; i < n; i++) {
        void *raw;
        u8 *b;
        t = effect_task_alloc(hellbiter_bite_strike_task);
        raw = t;
        b = raw;
        b[0x14] = i * 10 + (rand() % 6);
        b[0x15] = i;
        b[0x16] = i;
        b[0x17] = i;
        b[0x18] = 1;
        effect_task_enqueue(t);

        t = effect_task_alloc(hellbiter_bite_strike_task);
        raw = t;
        b = raw;
        b[0x14] = i * 10 + 30 + (rand() % 6);
        b[0x15] = i;
        b[0x16] = i;
        b[0x17] = i + 3;
        b[0x18] = 1;
        effect_task_enqueue(t);
    }
}
