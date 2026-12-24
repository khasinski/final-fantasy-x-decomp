#include "externs.h"
extern int fn_sys_29b830(int);
extern int fn_sys_2d0570(int);
extern int fn_sys_294578(int);
extern void fn_sys_1cdc58(void *, int);
extern int fn_sys_1cdaf8(void *);

int ego_effect_wait_ready(void) {
    for (;;) {
        switch (g_start_state) {
        case 0:
            if (fn_sys_29b830(2) == 0) {
                g_start_state += 1;
                continue;
            }
            return 0;
        case 1:
            if (fn_sys_2d0570(2) == 0) {
                g_start_state += 1;
                continue;
            }
            return 0;
        case 2:
            if (fn_sys_294578(2) != 0) {
                return 0;
            }
            fn_sys_1cdc58(g_effect_id, 1);
            g_start_state += 1;
            continue;
        case 3:
            if (fn_sys_1cdaf8(g_effect_id) > 0) {
                g_start_state += 1;
            }
            break;
        }
        return 0;
    }
}
