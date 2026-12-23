#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x04];
    int w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 b16;
    u8 pad17[0xAD];
    void *pC4;
    void *pC8;
} StateB48_09206_3cb0;

extern StateB48_09206_3cb0 D_01B00B48;
extern void shiva_summon_capture_prop_mdc(void);
extern void effect_chr_load_start(int);
extern void *effect_chr_alloc_with_mgrp(int);

void shiva_summon_load_props(void)
{
    effect_chr_load_start(0x3011);
    effect_chr_load_start(0x3013);
}

void shiva_summon_alloc_props(void)
{
    StateB48_09206_3cb0 *s = &D_01B00B48;
    void *h;

    h = effect_chr_alloc_with_mgrp(0x3011);
    s->pC4 = h;
    s->b15 = 0x20;
    Ch_EnClip(h, 0);

    h = effect_chr_alloc_with_mgrp(0x3013);
    s->pC8 = h;
    s->b16 = 0x21;
    Ch_EnClip(h, 0);

    s->w04 = 3;
    shiva_summon_capture_prop_mdc();
}
