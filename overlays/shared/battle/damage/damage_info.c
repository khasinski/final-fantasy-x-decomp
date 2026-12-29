#include "shared/target/effect_targets.h"

int MsGetDamageInfo(int eff, int chr, int *a, int *b, int *c);
int MsGetDamageStatus(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);

void effect_targets_fill_damage_info(int eff, P7Targets *targets, u8 *list)
{
    int i;
    int total;

    for (i = 0; i < 32; i++) {
        targets->ids[i] = 255;
        targets->handles[i] = 0;
    }
    total = 0;
    for (i = 0; i < targets->count; i++) {
        int id = list[i];
        P8Dmg *d = &targets->dmg[i];

        targets->ids[i] = id;
        targets->handles[id] = (sptr)effect_chr_get_handle(id);
        d->amount = MsGetDamageInfo(eff, id, &d->a, &d->b, &d->c);
        d->e = MsGetDamageStatus(eff, id, &d->f, 0, &d->g, 0, 0, 0);
        total += d->amount;
    }
    targets->total = total;
    targets->list = targets->ids;
}
