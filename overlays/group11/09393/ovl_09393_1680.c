/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B01680..0x01B017A0, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B01680..0x01B017A0 (1 function)
 */
#include "common.h"

extern u8 D_01B00740[];

int func_002EFD78(void);
void hellbiter_bite_strike_task(void);
u8 *effect_task_alloc(void *fn);
void effect_task_enqueue(void *p);

void hellbiter_spawn_bite_tasks(void)
{
    int n = *(int *)(D_01B00740 + 4) - 3;
    int i;
    u8 *t;

    for (i = 0; i < n; i++) {
        t = effect_task_alloc(hellbiter_bite_strike_task);
        t[0x14] = i * 10 + (func_002EFD78() % 6);
        t[0x15] = i;
        t[0x16] = i;
        t[0x17] = i;
        t[0x18] = 1;
        effect_task_enqueue(t);

        t = effect_task_alloc(hellbiter_bite_strike_task);
        t[0x14] = i * 10 + 30 + (func_002EFD78() % 6);
        t[0x15] = i;
        t[0x16] = i;
        t[0x17] = i + 3;
        t[0x18] = 1;
        effect_task_enqueue(t);
    }
}
