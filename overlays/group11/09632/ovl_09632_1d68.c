#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x04];
    int w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 pad16[0xAE];
    void *pC4;
} ObjB60;

extern ObjB60 D_01B00B60;

extern void effect_target_set_hide_effect(int, int);
extern void *effect_chr_alloc_with_mgrp(int);

void dark_yojimbo_summon_alloc_gate(void)
{
    ObjB60 *o = &D_01B00B60;
    void *p = effect_chr_alloc_with_mgrp(0x3016);

    o->pC4 = p;
    o->b15 = 0x20;
    Ch_EnClip(p, 0);
    {
        int v = 2;
        o->w04 = v;
    }
    effect_target_set_hide_effect(1, 1);
}
