/* tu_117 0x16f108-0x170398: low; unk_16F108 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

void *Kernel_GetItemName(int text_id)
{
    u8 *base;
    BattleItemData *table;
    if (text_id == 0) return g_KernelEmptyText;
    table = MsGetRomItem(text_id, &base);
    base += table->action.name.parts[0].offset;
    return base;
}

void *KernelSlotItemName_8c(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIds8C[0]);
}

void *KernelSlotItemName_8e(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIds8C[1]);
}

void *KernelSlotItemName_90(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIds8C[2]);
}

void *KernelSlotItemName_92(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIds8C[3]);
}

void *KernelSlotItemName_98(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIds98[0]);
}

void *KernelSlotItemName_9a(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIds98[1]);
}

void *KernelSlotItemName_9c(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIds98[2]);
}

void *KernelSlotItemName_9e(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIds98[3]);
}

void *KernelSlotItemName_a4(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIdsA4[0]);
}

void *KernelSlotItemName_a6(int i) {
    return Kernel_GetItemName(g_KernelSlotRecords[i].itemIdsA4[1]);
}

u8 KernelGetSlotByte168(int i) {
    return g_KernelSlotRecords[i].bA8[0];
}

u8 KernelGetSlotByte169(int i) {
    return g_KernelSlotRecords[i].bA8[1];
}

char *Kernel_GetAbilityName(int id) {
    if (id == 0) {
        return g_KernelEmptyText;
    }
    return (char *)TkMn2GetAbilityMes(id);
}

char *KernelSlotAbilityName_aa(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIdAA);
}

u8 KernelGetSlotByte173(int i) {
    return g_KernelSlotRecords[i].bAD;
}

u8 KernelGetSlotByte177(int i) {
    return g_KernelSlotRecords[i].bB1;
}

char *KernelSlotAbilityName_b2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[0]);
}

char *KernelSlotAbilityName_b4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[1]);
}

char *KernelSlotAbilityName_b6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[2]);
}

char *KernelSlotAbilityName_b8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[3]);
}

char *KernelSlotAbilityName_ba(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[4]);
}

char *KernelSlotAbilityName_bc(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[5]);
}

char *KernelSlotAbilityName_be(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[6]);
}

char *KernelSlotAbilityName_c0(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[7]);
}

char *KernelSlotAbilityName_c2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[8]);
}

char *KernelSlotAbilityName_c4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[9]);
}

char *KernelSlotAbilityName_c6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[10]);
}

char *KernelSlotAbilityName_c8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[11]);
}

char *KernelSlotAbilityName_ca(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[12]);
}

char *KernelSlotAbilityName_cc(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[13]);
}

char *KernelSlotAbilityName_ce(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[14]);
}

char *KernelSlotAbilityName_d0(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[15]);
}

char *KernelSlotAbilityName_d2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[16]);
}

char *KernelSlotAbilityName_d4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[17]);
}

char *KernelSlotAbilityName_d6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[18]);
}

char *KernelSlotAbilityName_d8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[19]);
}

char *KernelSlotAbilityName_da(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[20]);
}

char *KernelSlotAbilityName_dc(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[21]);
}

char *KernelSlotAbilityName_de(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[22]);
}

char *KernelSlotAbilityName_e0(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[23]);
}

char *KernelSlotAbilityName_e2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[24]);
}

char *KernelSlotAbilityName_e4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[25]);
}

char *KernelSlotAbilityName_e6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[26]);
}

char *KernelSlotAbilityName_e8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[27]);
}

char *KernelSlotAbilityName_ea(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[28]);
}

char *KernelSlotAbilityName_ec(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[29]);
}

char *KernelSlotAbilityName_ee(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[30]);
}

char *KernelSlotAbilityName_f0(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[31]);
}

char *KernelSlotAbilityName_f2(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[32]);
}

char *KernelSlotAbilityName_f4(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[33]);
}

char *KernelSlotAbilityName_f6(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[34]);
}

char *KernelSlotAbilityName_f8(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[35]);
}

char *KernelSlotAbilityName_fa(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[36]);
}

char *KernelSlotAbilityName_fc(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[37]);
}

char *KernelSlotAbilityName_fe(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[38]);
}

char *KernelSlotAbilityName_100(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[39]);
}

char *KernelSlotAbilityName_102(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[40]);
}

char *KernelSlotAbilityName_104(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[41]);
}

char *KernelSlotAbilityName_106(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[42]);
}

char *KernelSlotAbilityName_108(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[43]);
}

char *KernelSlotAbilityName_10a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[44]);
}

char *KernelSlotAbilityName_10c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[45]);
}

char *KernelSlotAbilityName_10e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[46]);
}

char *KernelSlotAbilityName_110(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[47]);
}

char *KernelSlotAbilityName_112(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[48]);
}

char *KernelSlotAbilityName_114(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[49]);
}

char *KernelSlotAbilityName_116(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[50]);
}

char *KernelSlotAbilityName_118(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[51]);
}

char *KernelSlotAbilityName_11a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[52]);
}

char *KernelSlotAbilityName_11c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[53]);
}

char *KernelSlotAbilityName_11e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[54]);
}

char *KernelSlotAbilityName_120(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[55]);
}

char *KernelSlotAbilityName_122(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[56]);
}

char *KernelSlotAbilityName_124(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[57]);
}

char *KernelSlotAbilityName_126(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[58]);
}

char *KernelSlotAbilityName_128(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[59]);
}

char *KernelSlotAbilityName_12a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[60]);
}

char *KernelSlotAbilityName_12c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[61]);
}

char *KernelSlotAbilityName_12e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[62]);
}

char *KernelSlotAbilityName_130(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[63]);
}

char *KernelSlotAbilityName_132(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[64]);
}

char *KernelSlotAbilityName_134(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[65]);
}

char *KernelSlotAbilityName_136(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[66]);
}

char *KernelSlotAbilityName_138(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[67]);
}

char *KernelSlotAbilityName_13a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[68]);
}

char *KernelSlotAbilityName_13c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[69]);
}

char *KernelSlotAbilityName_13e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[70]);
}

char *KernelSlotAbilityName_140(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[71]);
}

char *KernelSlotAbilityName_142(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[72]);
}

char *KernelSlotAbilityName_144(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[73]);
}

char *KernelSlotAbilityName_146(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[74]);
}

char *KernelSlotAbilityName_148(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[75]);
}

char *KernelSlotAbilityName_14a(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[76]);
}

char *KernelSlotAbilityName_14c(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[77]);
}

char *KernelSlotAbilityName_14e(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[78]);
}

char *KernelSlotAbilityName_150(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[79]);
}

char *KernelSlotAbilityName_152(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[80]);
}

char *KernelSlotAbilityName_154(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[81]);
}

char *KernelSlotAbilityName_156(int i) {
    return Kernel_GetAbilityName(g_KernelSlotRecords[i].abilityIds[82]);
}
