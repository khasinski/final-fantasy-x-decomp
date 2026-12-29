#include "shared/battle/effect_types.h"

struct Chr;

extern P8Targets g_targets;

extern s32 MsGetEff2Chr(int);
extern u8 *MsGetTargetList(int, int *);
extern struct Chr *effect_chr_get_handle(s32);
extern void effect_targets_fill_damage_info(s32, P8Targets *, u8 *);

void effect_targets_init_battle_no_arg(s32 effectKey) {
    P8Targets *p = &g_targets;

    p->mode = 0;
    p->chr = MsGetEff2Chr(effectKey);
    p->handle = effect_chr_get_handle(p->chr);
    effect_targets_fill_damage_info(effectKey, p, MsGetTargetList(effectKey, &p->count));
}

void effect_targets_init_field_no_arg(void) {
    P8Targets *p = &g_targets;
    s32 i;

    p->mode = 1;
    p->handle = effect_chr_get_handle(p->chr);
    for (i = 0; i < p->count; i++) {
        u8 idx = p->ids[i];
        p->handles[idx] = (sptr)effect_chr_get_handle(idx);
    }
    p->list = p->ids;
}
