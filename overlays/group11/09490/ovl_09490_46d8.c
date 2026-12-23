#include "common.h"

typedef struct {
    s32 unk00;
    s32 unk04;
    u8 *unk08;
    s32 unk0C;
    s32 unk10;
    u8 unk14[0x30];
    s32 unk44[0x20];
} Unk46D8;

extern Unk46D8 D_01B00D28;

extern s32 MsGetEff2Chr(int);
extern u8 *MsGetTargetList(int, int *);
extern s32 effect_chr_get_handle(s32);
extern void effect_targets_fill_damage_info(s32, Unk46D8 *, u8 *);

void effect_targets_init_battle_no_arg(s32 arg0) {
    Unk46D8 *p = &D_01B00D28;

    p->unk0C = 0;
    p->unk00 = MsGetEff2Chr(arg0);
    p->unk10 = effect_chr_get_handle(p->unk00);
    effect_targets_fill_damage_info(arg0, p, MsGetTargetList(arg0, &p->unk04));
}

void effect_targets_init_field_no_arg(void) {
    Unk46D8 *p = &D_01B00D28;
    s32 i;

    p->unk0C = 1;
    p->unk10 = effect_chr_get_handle(p->unk00);
    for (i = 0; i < p->unk04; i++) {
        u8 idx = p->unk14[i];
        p->unk44[idx] = effect_chr_get_handle(idx);
    }
    p->unk08 = p->unk14;
}
