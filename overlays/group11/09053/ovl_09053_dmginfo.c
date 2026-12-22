#include "p8_overlay.h"

int effect_chr_get_handle(int slot); /* DEBT(TYPE): returns a character handle */
int MsGetDamageInfo(int eff, int chr, int *a, int *b, int *c);
int MsGetDamageStatus(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);

void effect_targets_fill_damage_info(int eff, P8Targets *t, u8 *list)
{
    int i;
    int total;

    for (i = 0; i < 32; i++) {
        t->ids[i] = 255;
        t->handles[i] = 0;
    }
    total = 0;
    for (i = 0; i < t->count; i++) {
        int id = list[i];
        P8Dmg *d = &t->dmg[i];

        t->ids[i] = id;
        t->handles[id] = effect_chr_get_handle(id);
        d->amount = MsGetDamageInfo(eff, id, &d->a, &d->b, &d->c);
        d->e = MsGetDamageStatus(eff, id, &d->f, 0, &d->g, 0, 0, 0);
        total += d->amount;
    }
    t->total = total;
    t->list = t->ids;
}
