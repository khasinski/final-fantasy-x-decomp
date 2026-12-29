/* tu_118 0x170398-0x1709e0: low; unk_170398 (config/tu_map.tsv) */
/* Functions that the help menu and the hard disk menu (both sa_menu.c) call through tables. Most are the last
 * getters for ability names of a monster record, continued from sa_menu_names.c. One returns the size in sectors of one
 * of the 50 file groups of the disc that can be installed on the hard disk. The others change data: a byte or bit of
 * the event flags in the save, the flag that lets such a group be read from the hard disk, and paying gil. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

char *KernelMonsterLuluWeaponAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][0][3]);
}

char *KernelMonsterLuluWeaponAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][0][4]);
}

char *KernelMonsterLuluWeaponAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][0][5]);
}

char *KernelMonsterLuluWeaponAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][0][6]);
}

char *KernelMonsterLuluWeaponAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][0][7]);
}

char *KernelMonsterLuluArmorAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][1][0]);
}

char *KernelMonsterLuluArmorAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][1][1]);
}

char *KernelMonsterLuluArmorAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][1][2]);
}

char *KernelMonsterLuluArmorAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][1][3]);
}

char *KernelMonsterLuluArmorAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][1][4]);
}

char *KernelMonsterLuluArmorAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][1][5]);
}

char *KernelMonsterLuluArmorAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][1][6]);
}

char *KernelMonsterLuluArmorAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][1][7]);
}

char *KernelMonsterRikkuWeaponAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][0][0]);
}

char *KernelMonsterRikkuWeaponAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][0][1]);
}

char *KernelMonsterRikkuWeaponAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][0][2]);
}

char *KernelMonsterRikkuWeaponAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][0][3]);
}

char *KernelMonsterRikkuWeaponAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][0][4]);
}

char *KernelMonsterRikkuWeaponAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][0][5]);
}

char *KernelMonsterRikkuWeaponAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][0][6]);
}

char *KernelMonsterRikkuWeaponAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][0][7]);
}

char *KernelMonsterRikkuArmorAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][1][0]);
}

char *KernelMonsterRikkuArmorAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][1][1]);
}

char *KernelMonsterRikkuArmorAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][1][2]);
}

char *KernelMonsterRikkuArmorAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][1][3]);
}

char *KernelMonsterRikkuArmorAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][1][4]);
}

char *KernelMonsterRikkuArmorAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][1][5]);
}

char *KernelMonsterRikkuArmorAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][1][6]);
}

char *KernelMonsterRikkuArmorAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[6][1][7]);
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
