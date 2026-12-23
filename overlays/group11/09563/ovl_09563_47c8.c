#include "common.h"

#include "ovl_resident.h"

extern int op_get_chrhd_all_list(int *);


void event_hide_all_chr_effects(void)
{
    int buf[256];
    int n = op_get_chrhd_all_list(buf);
    int i;
    for (i = 0; i < n; i++) {
        Ch_SetHideEffect(buf[i], 1);
    }
}

void event_show_all_chr_effects(void)
{
    int buf[256];
    int n = op_get_chrhd_all_list(buf);
    int i;
    for (i = 0; i < n; i++) {
        Ch_SetHideEffect(buf[i], 0);
    }
}
