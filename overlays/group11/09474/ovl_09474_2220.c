#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x04];
    int w04;
    u8 pad08[0x0E];
    u8 b16;
    u8 pad17[0xAD];
    void *pC4;
} OvlEA8;

extern OvlEA8 D_01B00EA8;

extern void effect_target_set_hide_effect(int, int);
extern void effect_chr_load_start(int);
extern void *effect_chr_alloc_with_mgrp(int);

void yojimbo_summon_load_gate(void)
{
    effect_chr_load_start(0x3016);
}

void yojimbo_summon_alloc_gate(void)
{
    OvlEA8 *s0 = &D_01B00EA8;
    void *v0 = effect_chr_alloc_with_mgrp(0x3016);

    s0->pC4 = v0;
    s0->b16 = 0x20;
    Ch_EnClip(v0, 0);
    {
        int three = 3;
        s0->w04 = three;
    }
    effect_target_set_hide_effect(2, 1);
}
