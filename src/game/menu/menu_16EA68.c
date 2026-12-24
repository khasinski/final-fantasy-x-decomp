/* tu_116 0x16ea68-0x16f108: low; unk_16EA68 (config/tu_map.tsv) */
/* Getters of the help menu (to_1691C8.c), which calls them through its table of condition functions to test values
 * and fill in texts. The first ones tell whether a character has learned a command (0x3113 to 0x311E). The others
 * return the monster name or a number of one of the records that the menu loads when it starts; the numbers are named
 * only by their offset. */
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

/* Slot record accessors: the numbers in the names of the KernelGetSlot functions are offsets in KernelSlotRecord. */

u8 *KernelGetSlotMonsterName(int i) {
    return g_KernelSlotRecords[i].name;
}

s32 KernelGetSlotWord20(int i) {
    return g_KernelSlotRecords[i].maxHp;
}

u8 KernelGetSlotByte32(int i) {
    return g_KernelSlotRecords[i].stats[0];
}

u8 KernelGetSlotByte34(int i) {
    return g_KernelSlotRecords[i].stats[2];
}

u8 KernelGetSlotByte43(int i) {
    return g_KernelSlotRecords[i].elements[0];
}

u8 KernelGetSlotByte44(int i) {
    return g_KernelSlotRecords[i].elements[1];
}

u8 KernelGetSlotByte45(int i) {
    return g_KernelSlotRecords[i].elements[2];
}

u8 KernelGetSlotByte46(int i) {
    return g_KernelSlotRecords[i].elements[3];
}

u8 KernelGetSlotByte47(int i) {
    return g_KernelSlotRecords[i].statusResist[0];
}

u8 KernelGetSlotByte48(int i) {
    return g_KernelSlotRecords[i].statusResist[1];
}

u8 KernelGetSlotByte49(int i) {
    return g_KernelSlotRecords[i].statusResist[2];
}

u8 KernelGetSlotByte50(int i) {
    return g_KernelSlotRecords[i].statusResist[3];
}

u8 KernelGetSlotByte51(int i) {
    return g_KernelSlotRecords[i].statusResist[4];
}

u8 KernelGetSlotByte52(int i) {
    return g_KernelSlotRecords[i].statusResist[5];
}

u8 KernelGetSlotByte53(int i) {
    return g_KernelSlotRecords[i].statusResist[6];
}

u8 KernelGetSlotByte54(int i) {
    return g_KernelSlotRecords[i].statusResist[7];
}

u8 KernelGetSlotByte55(int i) {
    return g_KernelSlotRecords[i].statusResist[8];
}

u8 KernelGetSlotByte56(int i) {
    return g_KernelSlotRecords[i].statusResist[9];
}

u8 KernelGetSlotByte57(int i) {
    return g_KernelSlotRecords[i].statusResist[10];
}

u8 KernelGetSlotByte58(int i) {
    return g_KernelSlotRecords[i].statusResist[11];
}

u8 KernelGetSlotByte59(int i) {
    return g_KernelSlotRecords[i].statusResist[12];
}

u8 KernelGetSlotByte60(int i) {
    return g_KernelSlotRecords[i].statusResist[13];
}

u8 KernelGetSlotByte61(int i) {
    return g_KernelSlotRecords[i].statusResist[14];
}

u8 KernelGetSlotByte62(int i) {
    return g_KernelSlotRecords[i].statusResist[15];
}

u8 KernelGetSlotByte63(int i) {
    return g_KernelSlotRecords[i].statusResist[16];
}

u8 KernelGetSlotByte64(int i) {
    return g_KernelSlotRecords[i].statusResist[17];
}

u8 KernelGetSlotByte65(int i) {
    return g_KernelSlotRecords[i].statusResist[18];
}

u8 KernelGetSlotByte66(int i) {
    return g_KernelSlotRecords[i].statusResist[19];
}

u8 KernelGetSlotByte67(int i) {
    return g_KernelSlotRecords[i].statusResist[20];
}

u8 KernelGetSlotByte68(int i) {
    return g_KernelSlotRecords[i].statusResist[21];
}

u8 KernelGetSlotByte69(int i) {
    return g_KernelSlotRecords[i].statusResist[22];
}

u8 KernelGetSlotByte70(int i) {
    return g_KernelSlotRecords[i].statusResist[23];
}

u8 KernelGetSlotByte71(int i) {
    return g_KernelSlotRecords[i].statusResist[24];
}

u16 KernelGetSlotHalf78(int i) {
    return g_KernelSlotRecords[i].extraStatusResist;
}

u16 KernelGetSlotHalf128(int i) {
    return g_KernelSlotRecords[i].gil;
}

u16 KernelGetSlotHalf130(int i) {
    return g_KernelSlotRecords[i].ap[0];
}

u16 KernelGetSlotHalf132(int i) {
    return g_KernelSlotRecords[i].ap[1];
}

u8 KernelGetSlotByte136(int i) {
    return g_KernelSlotRecords[i].dropRates[0];
}

u8 KernelGetSlotByte137(int i) {
    return g_KernelSlotRecords[i].dropRates[1];
}

u8 KernelGetSlotByte138(int i) {
    return g_KernelSlotRecords[i].stealRate;
}

u8 KernelGetSlotByte139(int i) {
    return g_KernelSlotRecords[i].equipmentRate;
}
