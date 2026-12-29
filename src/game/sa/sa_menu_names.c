/* tu_117 0x16f108-0x170398: low; unk_16F108 (config/tu_map.tsv) */
/* Getters of the help menu (sa_menu.c), which calls them through its table of condition functions to fill in texts.
 * Almost every one returns the name of an item or ability whose id stands in one of the monster records that the menu
 * loads when it starts; id 0 gives an empty text. The ability names go on in sa_menu_names_ext.c. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

void *Kernel_GetItemName(int item)
{
    u8 *text;
    BattleItemData *data;
    if (item == 0) return g_KernelEmptyText;
    data = MsGetRomItem(item, &text);
    text += data->action.name.parts[0].offset;
    return text;
}

void *KernelMonsterNormalDropName0(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].drops[0].itemIds[0]);
}

void *KernelMonsterNormalDropName1(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].drops[0].itemIds[1]);
}

void *KernelMonsterNormalDropName2(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].drops[0].itemIds[2]);
}

void *KernelMonsterNormalDropName3(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].drops[0].itemIds[3]);
}

void *KernelMonsterOverkillDropName0(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].drops[1].itemIds[0]);
}

void *KernelMonsterOverkillDropName1(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].drops[1].itemIds[1]);
}

void *KernelMonsterOverkillDropName2(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].drops[1].itemIds[2]);
}

void *KernelMonsterOverkillDropName3(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].drops[1].itemIds[3]);
}

void *KernelMonsterStealCommonName(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].stealItems[0]);
}

void *KernelMonsterStealRareName(int i) {
    return Kernel_GetItemName(g_KernelMonsterRecords[i].stealItems[1]);
}

u8 KernelMonsterStealCommonQuantity(int i) {
    return g_KernelMonsterRecords[i].stealQuantities[0];
}

u8 KernelMonsterStealRareQuantity(int i) {
    return g_KernelMonsterRecords[i].stealQuantities[1];
}

char *Kernel_GetAbilityName(int id) {
    if (id == 0) {
        return g_KernelEmptyText;
    }
    return (char *)TkMn2GetAbilityMes(id);
}

char *KernelMonsterBribeItemName(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].bribeItem);
}

u8 KernelMonsterSlotRollBase(int i) {
    return g_KernelMonsterRecords[i].slotRollBase;
}

u8 KernelMonsterAbilityRollBase(int i) {
    return g_KernelMonsterRecords[i].abilityRollBase;
}

char *KernelMonsterTidusWeaponAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][0][0]);
}

char *KernelMonsterTidusWeaponAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][0][1]);
}

char *KernelMonsterTidusWeaponAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][0][2]);
}

char *KernelMonsterTidusWeaponAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][0][3]);
}

char *KernelMonsterTidusWeaponAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][0][4]);
}

char *KernelMonsterTidusWeaponAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][0][5]);
}

char *KernelMonsterTidusWeaponAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][0][6]);
}

char *KernelMonsterTidusWeaponAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][0][7]);
}

char *KernelMonsterTidusArmorAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][1][0]);
}

char *KernelMonsterTidusArmorAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][1][1]);
}

char *KernelMonsterTidusArmorAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][1][2]);
}

char *KernelMonsterTidusArmorAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][1][3]);
}

char *KernelMonsterTidusArmorAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][1][4]);
}

char *KernelMonsterTidusArmorAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][1][5]);
}

char *KernelMonsterTidusArmorAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][1][6]);
}

char *KernelMonsterTidusArmorAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[0][1][7]);
}

char *KernelMonsterYunaWeaponAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][0][0]);
}

char *KernelMonsterYunaWeaponAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][0][1]);
}

char *KernelMonsterYunaWeaponAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][0][2]);
}

char *KernelMonsterYunaWeaponAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][0][3]);
}

char *KernelMonsterYunaWeaponAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][0][4]);
}

char *KernelMonsterYunaWeaponAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][0][5]);
}

char *KernelMonsterYunaWeaponAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][0][6]);
}

char *KernelMonsterYunaWeaponAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][0][7]);
}

char *KernelMonsterYunaArmorAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][1][0]);
}

char *KernelMonsterYunaArmorAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][1][1]);
}

char *KernelMonsterYunaArmorAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][1][2]);
}

char *KernelMonsterYunaArmorAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][1][3]);
}

char *KernelMonsterYunaArmorAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][1][4]);
}

char *KernelMonsterYunaArmorAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][1][5]);
}

char *KernelMonsterYunaArmorAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][1][6]);
}

char *KernelMonsterYunaArmorAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[1][1][7]);
}

char *KernelMonsterAuronWeaponAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][0][0]);
}

char *KernelMonsterAuronWeaponAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][0][1]);
}

char *KernelMonsterAuronWeaponAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][0][2]);
}

char *KernelMonsterAuronWeaponAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][0][3]);
}

char *KernelMonsterAuronWeaponAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][0][4]);
}

char *KernelMonsterAuronWeaponAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][0][5]);
}

char *KernelMonsterAuronWeaponAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][0][6]);
}

char *KernelMonsterAuronWeaponAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][0][7]);
}

char *KernelMonsterAuronArmorAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][1][0]);
}

char *KernelMonsterAuronArmorAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][1][1]);
}

char *KernelMonsterAuronArmorAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][1][2]);
}

char *KernelMonsterAuronArmorAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][1][3]);
}

char *KernelMonsterAuronArmorAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][1][4]);
}

char *KernelMonsterAuronArmorAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][1][5]);
}

char *KernelMonsterAuronArmorAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][1][6]);
}

char *KernelMonsterAuronArmorAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[2][1][7]);
}

char *KernelMonsterKimahriWeaponAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][0][0]);
}

char *KernelMonsterKimahriWeaponAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][0][1]);
}

char *KernelMonsterKimahriWeaponAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][0][2]);
}

char *KernelMonsterKimahriWeaponAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][0][3]);
}

char *KernelMonsterKimahriWeaponAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][0][4]);
}

char *KernelMonsterKimahriWeaponAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][0][5]);
}

char *KernelMonsterKimahriWeaponAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][0][6]);
}

char *KernelMonsterKimahriWeaponAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][0][7]);
}

char *KernelMonsterKimahriArmorAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][1][0]);
}

char *KernelMonsterKimahriArmorAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][1][1]);
}

char *KernelMonsterKimahriArmorAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][1][2]);
}

char *KernelMonsterKimahriArmorAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][1][3]);
}

char *KernelMonsterKimahriArmorAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][1][4]);
}

char *KernelMonsterKimahriArmorAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][1][5]);
}

char *KernelMonsterKimahriArmorAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][1][6]);
}

char *KernelMonsterKimahriArmorAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[3][1][7]);
}

char *KernelMonsterWakkaWeaponAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][0][0]);
}

char *KernelMonsterWakkaWeaponAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][0][1]);
}

char *KernelMonsterWakkaWeaponAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][0][2]);
}

char *KernelMonsterWakkaWeaponAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][0][3]);
}

char *KernelMonsterWakkaWeaponAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][0][4]);
}

char *KernelMonsterWakkaWeaponAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][0][5]);
}

char *KernelMonsterWakkaWeaponAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][0][6]);
}

char *KernelMonsterWakkaWeaponAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][0][7]);
}

char *KernelMonsterWakkaArmorAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][1][0]);
}

char *KernelMonsterWakkaArmorAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][1][1]);
}

char *KernelMonsterWakkaArmorAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][1][2]);
}

char *KernelMonsterWakkaArmorAbility3(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][1][3]);
}

char *KernelMonsterWakkaArmorAbility4(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][1][4]);
}

char *KernelMonsterWakkaArmorAbility5(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][1][5]);
}

char *KernelMonsterWakkaArmorAbility6(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][1][6]);
}

char *KernelMonsterWakkaArmorAbility7(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[4][1][7]);
}

char *KernelMonsterLuluWeaponAbility0(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][0][0]);
}

char *KernelMonsterLuluWeaponAbility1(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][0][1]);
}

char *KernelMonsterLuluWeaponAbility2(int i) {
    return Kernel_GetAbilityName(g_KernelMonsterRecords[i].equipmentAbilities[5][0][2]);
}
