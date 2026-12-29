/* tu_116 0x16ea68-0x16f108: low; unk_16EA68 (config/tu_map.tsv) */
/* Getters of the help menu (sa_menu.c), which calls them through its table of condition functions to test values
 * and fill in texts. The first ones tell whether a character has learned a command (0x3113 to 0x311E). The others
 * return the monster name or a number of one of the records that the menu loads when it starts. */
#include "common.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"
#include "ffx/yi_map.h"

int KernelSaveCommand_3113(int chr) {
    return MsGetSaveCommand(chr, 0x3113);
}

int KernelSaveCommand_3114(int chr) {
    return MsGetSaveCommand(chr, 0x3114);
}

int KernelSaveCommand_3115(int chr) {
    return MsGetSaveCommand(chr, 0x3115);
}

int KernelSaveCommand_3116(int chr) {
    return MsGetSaveCommand(chr, 0x3116);
}

int KernelSaveCommand_3117(int chr) {
    return MsGetSaveCommand(chr, 0x3117);
}

int KernelSaveCommand_3118(int chr) {
    return MsGetSaveCommand(chr, 0x3118);
}

int KernelSaveCommand_3119(int chr) {
    return MsGetSaveCommand(chr, 0x3119);
}

int KernelSaveCommand_311a(int chr) {
    return MsGetSaveCommand(chr, 0x311A);
}

int KernelSaveCommand_311b(int chr) {
    return MsGetSaveCommand(chr, 0x311B);
}

int KernelSaveCommand_311c(int chr) {
    return MsGetSaveCommand(chr, 0x311C);
}

int KernelSaveCommand_311d(int chr) {
    return MsGetSaveCommand(chr, 0x311D);
}

int KernelSaveCommand_311e(int chr) {
    return MsGetSaveCommand(chr, 0x311E);
}

/* Fields of KernelMonsterRecord. Resistances follow BattleStatusBit, then BattleTimedStatus. */

u8 *KernelMonsterName(int i) {
    return g_KernelMonsterRecords[i].name;
}

s32 KernelMonsterMaxHp(int i) {
    return g_KernelMonsterRecords[i].maxHp;
}

u8 KernelMonsterStrength(int i) {
    return g_KernelMonsterRecords[i].stats[0];
}

u8 KernelMonsterMagic(int i) {
    return g_KernelMonsterRecords[i].stats[2];
}

u8 KernelMonsterElementAbsorb(int i) {
    return g_KernelMonsterRecords[i].elements[0];
}

u8 KernelMonsterElementNull(int i) {
    return g_KernelMonsterRecords[i].elements[1];
}

u8 KernelMonsterElementResist(int i) {
    return g_KernelMonsterRecords[i].elements[2];
}

u8 KernelMonsterElementWeak(int i) {
    return g_KernelMonsterRecords[i].elements[3];
}

u8 KernelMonsterDeathResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[0];
}

u8 KernelMonsterZombieResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[1];
}

u8 KernelMonsterStoneResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[2];
}

u8 KernelMonsterPoisonResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[3];
}

u8 KernelMonsterPowerBreakResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[4];
}

u8 KernelMonsterMagicBreakResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[5];
}

u8 KernelMonsterArmorBreakResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[6];
}

u8 KernelMonsterMentalBreakResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[7];
}

u8 KernelMonsterConfuseResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[8];
}

u8 KernelMonsterBerserkResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[9];
}

u8 KernelMonsterProvokeResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[10];
}

u8 KernelMonsterThreatenResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[11];
}

u8 KernelMonsterSleepResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[12];
}

u8 KernelMonsterSilenceResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[13];
}

u8 KernelMonsterDarknessResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[14];
}

u8 KernelMonsterShellResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[15];
}

u8 KernelMonsterProtectResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[16];
}

u8 KernelMonsterReflectResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[17];
}

u8 KernelMonsterNulTideResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[18];
}

u8 KernelMonsterNulBlazeResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[19];
}

u8 KernelMonsterNulShockResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[20];
}

u8 KernelMonsterNulFrostResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[21];
}

u8 KernelMonsterRegenResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[22];
}

u8 KernelMonsterHasteResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[23];
}

u8 KernelMonsterSlowResist(int i) {
    return g_KernelMonsterRecords[i].statusResist[24];
}

u16 KernelMonsterExtraStatusResist(int i) {
    return g_KernelMonsterRecords[i].extraStatusResist;
}

u16 KernelMonsterGil(int i) {
    return g_KernelMonsterRecords[i].gil;
}

u16 KernelMonsterAp(int i) {
    return g_KernelMonsterRecords[i].ap[0];
}

u16 KernelMonsterOverkillAp(int i) {
    return g_KernelMonsterRecords[i].ap[1];
}

u8 KernelMonsterDropRate0(int i) {
    return g_KernelMonsterRecords[i].dropRates[0];
}

u8 KernelMonsterDropRate1(int i) {
    return g_KernelMonsterRecords[i].dropRates[1];
}

u8 KernelMonsterStealRate(int i) {
    return g_KernelMonsterRecords[i].stealRate;
}

u8 KernelMonsterEquipmentRate(int i) {
    return g_KernelMonsterRecords[i].equipmentRate;
}
