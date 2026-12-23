/* tu_118 0x170398-0x1709e0: low; unk_170398 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

char *KernelSlotAbilityName_158(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[83]);
}

char *KernelSlotAbilityName_15a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[84]);
}

char *KernelSlotAbilityName_15c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[85]);
}

char *KernelSlotAbilityName_15e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[86]);
}

char *KernelSlotAbilityName_160(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[87]);
}

char *KernelSlotAbilityName_162(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[88]);
}

char *KernelSlotAbilityName_164(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[89]);
}

char *KernelSlotAbilityName_166(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[90]);
}

char *KernelSlotAbilityName_168(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[91]);
}

char *KernelSlotAbilityName_16a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[92]);
}

char *KernelSlotAbilityName_16c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[93]);
}

char *KernelSlotAbilityName_16e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[94]);
}

char *KernelSlotAbilityName_170(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[95]);
}

char *KernelSlotAbilityName_172(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[96]);
}

char *KernelSlotAbilityName_174(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[97]);
}

char *KernelSlotAbilityName_176(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[98]);
}

char *KernelSlotAbilityName_178(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[99]);
}

char *KernelSlotAbilityName_17a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[100]);
}

char *KernelSlotAbilityName_17c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[101]);
}

char *KernelSlotAbilityName_17e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[102]);
}

char *KernelSlotAbilityName_180(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[103]);
}

char *KernelSlotAbilityName_182(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[104]);
}

char *KernelSlotAbilityName_184(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[105]);
}

char *KernelSlotAbilityName_186(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[106]);
}

char *KernelSlotAbilityName_188(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[107]);
}

char *KernelSlotAbilityName_18a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[108]);
}

char *KernelSlotAbilityName_18c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[109]);
}

char *KernelSlotAbilityName_18e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[110]);
}

char *KernelSlotAbilityName_190(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[111]);
}

s64 Thunk_hdd_head_sectors(s32 i) {
    return hdd_head_sectors(i);
}

void KernelSetEventByte(int i, int v) {
    ((u8 *)MsGetSaveEventFlag())[i] = v;
}

void KernelSetEventBit(int i, int v) {
    u8 *p = (u8 *)MsGetSaveEventFlag() + i / 8;
    int mask = 1 << (i & 7);

    *p &= ~mask;
    if (v != 0) {
        *p |= mask;
    }
}

void Thunk_SetTableEntry(int i, int v) {
    hdd_rmode_set(i, v);
}

void Thunk_MsPayGIL(int cost) {
    MsPayGIL(cost);
}
