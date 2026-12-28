/* tu_118 0x170398-0x1709e0: low; unk_170398 (config/tu_map.tsv) */
/* Functions that the help menu and the hard disk menu (both to_1691C8.c) call through tables. Most are the last
 * getters for ability names of a monster record, continued from menu_16F108.c. One returns the size in sectors of one
 * of the 50 file groups of the disc that can be installed on the hard disk. The others change data: a byte or bit of
 * the event flags in the save, the flag that lets such a group be read from the hard disk, and paying gil. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

char *KernelSlotAbilityName_158(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][0][3]);
}

char *KernelSlotAbilityName_15a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][0][4]);
}

char *KernelSlotAbilityName_15c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][0][5]);
}

char *KernelSlotAbilityName_15e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][0][6]);
}

char *KernelSlotAbilityName_160(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][0][7]);
}

char *KernelSlotAbilityName_162(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][1][0]);
}

char *KernelSlotAbilityName_164(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][1][1]);
}

char *KernelSlotAbilityName_166(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][1][2]);
}

char *KernelSlotAbilityName_168(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][1][3]);
}

char *KernelSlotAbilityName_16a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][1][4]);
}

char *KernelSlotAbilityName_16c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][1][5]);
}

char *KernelSlotAbilityName_16e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][1][6]);
}

char *KernelSlotAbilityName_170(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][1][7]);
}

char *KernelSlotAbilityName_172(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][0][0]);
}

char *KernelSlotAbilityName_174(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][0][1]);
}

char *KernelSlotAbilityName_176(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][0][2]);
}

char *KernelSlotAbilityName_178(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][0][3]);
}

char *KernelSlotAbilityName_17a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][0][4]);
}

char *KernelSlotAbilityName_17c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][0][5]);
}

char *KernelSlotAbilityName_17e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][0][6]);
}

char *KernelSlotAbilityName_180(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][0][7]);
}

char *KernelSlotAbilityName_182(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][1][0]);
}

char *KernelSlotAbilityName_184(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][1][1]);
}

char *KernelSlotAbilityName_186(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][1][2]);
}

char *KernelSlotAbilityName_188(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][1][3]);
}

char *KernelSlotAbilityName_18a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][1][4]);
}

char *KernelSlotAbilityName_18c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][1][5]);
}

char *KernelSlotAbilityName_18e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][1][6]);
}

char *KernelSlotAbilityName_190(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[6][1][7]);
}

s64 Thunk_hdd_head_sectors(s32 i) {
    return hdd_head_sectors(i);
}

void KernelSetEventByte(int index, int value) {
    ((u8 *)MsGetSaveEventFlag())[index] = value;
}

void KernelSetEventBit(int bit, int on) {
    u8 *byte = (u8 *)MsGetSaveEventFlag() + bit / 8;
    int mask = 1 << (bit & 7);

    *byte &= ~mask;
    if (on != 0) {
        *byte |= mask;
    }
}

void Thunk_SetTableEntry(int index, int value) {
    hdd_rmode_set(index, value);
}

void Thunk_MsPayGIL(int cost) {
    MsPayGIL(cost);
}
