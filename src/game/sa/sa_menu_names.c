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

void *KernelSlotItemName_8c(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].drops[0].itemIds[0]);
}

void *KernelSlotItemName_8e(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].drops[0].itemIds[1]);
}

void *KernelSlotItemName_90(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].drops[0].itemIds[2]);
}

void *KernelSlotItemName_92(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].drops[0].itemIds[3]);
}

void *KernelSlotItemName_98(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].drops[1].itemIds[0]);
}

void *KernelSlotItemName_9a(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].drops[1].itemIds[1]);
}

void *KernelSlotItemName_9c(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].drops[1].itemIds[2]);
}

void *KernelSlotItemName_9e(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].drops[1].itemIds[3]);
}

void *KernelSlotItemName_a4(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].stealItems[0]);
}

void *KernelSlotItemName_a6(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].stealItems[1]);
}

u8 KernelGetSlotByte168(int i) {
    return g_KernelSlotRecords[i].stealQuantities[0];
}

u8 KernelGetSlotByte169(int i) {
    return g_KernelSlotRecords[i].stealQuantities[1];
}

char *Kernel_GetAbilityName(int id) {
    if (id == 0) {
        return g_KernelEmptyText;
    }
    return (char *)TkMn2GetAbilityMes(id);
}

char *KernelSlotAbilityName_aa(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].bribeItem);
}

u8 KernelGetSlotByte173(int i) {
    return g_KernelSlotRecords[i].slotRollBase;
}

u8 KernelGetSlotByte177(int i) {
    return g_KernelSlotRecords[i].abilityRollBase;
}

char *KernelSlotAbilityName_b2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][0][0]);
}

char *KernelSlotAbilityName_b4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][0][1]);
}

char *KernelSlotAbilityName_b6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][0][2]);
}

char *KernelSlotAbilityName_b8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][0][3]);
}

char *KernelSlotAbilityName_ba(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][0][4]);
}

char *KernelSlotAbilityName_bc(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][0][5]);
}

char *KernelSlotAbilityName_be(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][0][6]);
}

char *KernelSlotAbilityName_c0(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][0][7]);
}

char *KernelSlotAbilityName_c2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][1][0]);
}

char *KernelSlotAbilityName_c4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][1][1]);
}

char *KernelSlotAbilityName_c6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][1][2]);
}

char *KernelSlotAbilityName_c8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][1][3]);
}

char *KernelSlotAbilityName_ca(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][1][4]);
}

char *KernelSlotAbilityName_cc(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][1][5]);
}

char *KernelSlotAbilityName_ce(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][1][6]);
}

char *KernelSlotAbilityName_d0(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[0][1][7]);
}

char *KernelSlotAbilityName_d2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][0][0]);
}

char *KernelSlotAbilityName_d4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][0][1]);
}

char *KernelSlotAbilityName_d6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][0][2]);
}

char *KernelSlotAbilityName_d8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][0][3]);
}

char *KernelSlotAbilityName_da(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][0][4]);
}

char *KernelSlotAbilityName_dc(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][0][5]);
}

char *KernelSlotAbilityName_de(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][0][6]);
}

char *KernelSlotAbilityName_e0(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][0][7]);
}

char *KernelSlotAbilityName_e2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][1][0]);
}

char *KernelSlotAbilityName_e4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][1][1]);
}

char *KernelSlotAbilityName_e6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][1][2]);
}

char *KernelSlotAbilityName_e8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][1][3]);
}

char *KernelSlotAbilityName_ea(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][1][4]);
}

char *KernelSlotAbilityName_ec(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][1][5]);
}

char *KernelSlotAbilityName_ee(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][1][6]);
}

char *KernelSlotAbilityName_f0(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[1][1][7]);
}

char *KernelSlotAbilityName_f2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][0][0]);
}

char *KernelSlotAbilityName_f4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][0][1]);
}

char *KernelSlotAbilityName_f6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][0][2]);
}

char *KernelSlotAbilityName_f8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][0][3]);
}

char *KernelSlotAbilityName_fa(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][0][4]);
}

char *KernelSlotAbilityName_fc(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][0][5]);
}

char *KernelSlotAbilityName_fe(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][0][6]);
}

char *KernelSlotAbilityName_100(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][0][7]);
}

char *KernelSlotAbilityName_102(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][1][0]);
}

char *KernelSlotAbilityName_104(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][1][1]);
}

char *KernelSlotAbilityName_106(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][1][2]);
}

char *KernelSlotAbilityName_108(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][1][3]);
}

char *KernelSlotAbilityName_10a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][1][4]);
}

char *KernelSlotAbilityName_10c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][1][5]);
}

char *KernelSlotAbilityName_10e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][1][6]);
}

char *KernelSlotAbilityName_110(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[2][1][7]);
}

char *KernelSlotAbilityName_112(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][0][0]);
}

char *KernelSlotAbilityName_114(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][0][1]);
}

char *KernelSlotAbilityName_116(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][0][2]);
}

char *KernelSlotAbilityName_118(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][0][3]);
}

char *KernelSlotAbilityName_11a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][0][4]);
}

char *KernelSlotAbilityName_11c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][0][5]);
}

char *KernelSlotAbilityName_11e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][0][6]);
}

char *KernelSlotAbilityName_120(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][0][7]);
}

char *KernelSlotAbilityName_122(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][1][0]);
}

char *KernelSlotAbilityName_124(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][1][1]);
}

char *KernelSlotAbilityName_126(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][1][2]);
}

char *KernelSlotAbilityName_128(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][1][3]);
}

char *KernelSlotAbilityName_12a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][1][4]);
}

char *KernelSlotAbilityName_12c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][1][5]);
}

char *KernelSlotAbilityName_12e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][1][6]);
}

char *KernelSlotAbilityName_130(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[3][1][7]);
}

char *KernelSlotAbilityName_132(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][0][0]);
}

char *KernelSlotAbilityName_134(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][0][1]);
}

char *KernelSlotAbilityName_136(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][0][2]);
}

char *KernelSlotAbilityName_138(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][0][3]);
}

char *KernelSlotAbilityName_13a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][0][4]);
}

char *KernelSlotAbilityName_13c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][0][5]);
}

char *KernelSlotAbilityName_13e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][0][6]);
}

char *KernelSlotAbilityName_140(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][0][7]);
}

char *KernelSlotAbilityName_142(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][1][0]);
}

char *KernelSlotAbilityName_144(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][1][1]);
}

char *KernelSlotAbilityName_146(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][1][2]);
}

char *KernelSlotAbilityName_148(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][1][3]);
}

char *KernelSlotAbilityName_14a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][1][4]);
}

char *KernelSlotAbilityName_14c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][1][5]);
}

char *KernelSlotAbilityName_14e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][1][6]);
}

char *KernelSlotAbilityName_150(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[4][1][7]);
}

char *KernelSlotAbilityName_152(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][0][0]);
}

char *KernelSlotAbilityName_154(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][0][1]);
}

char *KernelSlotAbilityName_156(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].equipmentAbilities[5][0][2]);
}
