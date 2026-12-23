/* tu_116 0x16ea68-0x16f108: low; unk_16EA68 (config/tu_map.tsv) */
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

/* Slot record accessors: KernelSlotRecord byte getters and text-name getters (Kernel_GetAbilityName(KernelSlotRecord.abilityIds[k])). */

int KernelSaveCommand_311d(int chr) {
    return MsGetSaveCommand(chr, 0x311D);
}

int KernelSaveCommand_311e(int chr) {
    return MsGetSaveCommand(chr, 0x311E);
}

u8 *KernelGetSlotMonsterName(int i) {
    return g_KernelSlotRecords[i].name;
}

s32 KernelGetSlotWord20(int i) {
    return g_KernelSlotRecords[i].w14;
}

u8 KernelGetSlotByte32(int i) {
    return g_KernelSlotRecords[i].b20[0];
}

u8 KernelGetSlotByte34(int i) {
    return g_KernelSlotRecords[i].b20[2];
}

u8 KernelGetSlotByte43(int i) {
    return g_KernelSlotRecords[i].b20[11];
}

u8 KernelGetSlotByte44(int i) {
    return g_KernelSlotRecords[i].b20[12];
}

u8 KernelGetSlotByte45(int i) {
    return g_KernelSlotRecords[i].b20[13];
}

u8 KernelGetSlotByte46(int i) {
    return g_KernelSlotRecords[i].b20[14];
}

u8 KernelGetSlotByte47(int i) {
    return g_KernelSlotRecords[i].b20[15];
}

u8 KernelGetSlotByte48(int i) {
    return g_KernelSlotRecords[i].b20[16];
}

u8 KernelGetSlotByte49(int i) {
    return g_KernelSlotRecords[i].b20[17];
}

u8 KernelGetSlotByte50(int i) {
    return g_KernelSlotRecords[i].b20[18];
}

u8 KernelGetSlotByte51(int i) {
    return g_KernelSlotRecords[i].b20[19];
}

u8 KernelGetSlotByte52(int i) {
    return g_KernelSlotRecords[i].b20[20];
}

u8 KernelGetSlotByte53(int i) {
    return g_KernelSlotRecords[i].b20[21];
}

u8 KernelGetSlotByte54(int i) {
    return g_KernelSlotRecords[i].b20[22];
}

u8 KernelGetSlotByte55(int i) {
    return g_KernelSlotRecords[i].b20[23];
}

u8 KernelGetSlotByte56(int i) {
    return g_KernelSlotRecords[i].b20[24];
}

u8 KernelGetSlotByte57(int i) {
    return g_KernelSlotRecords[i].b20[25];
}

u8 KernelGetSlotByte58(int i) {
    return g_KernelSlotRecords[i].b20[26];
}

u8 KernelGetSlotByte59(int i) {
    return g_KernelSlotRecords[i].b20[27];
}

u8 KernelGetSlotByte60(int i) {
    return g_KernelSlotRecords[i].b20[28];
}

u8 KernelGetSlotByte61(int i) {
    return g_KernelSlotRecords[i].b20[29];
}

u8 KernelGetSlotByte62(int i) {
    return g_KernelSlotRecords[i].b20[30];
}

u8 KernelGetSlotByte63(int i) {
    return g_KernelSlotRecords[i].b20[31];
}

u8 KernelGetSlotByte64(int i) {
    return g_KernelSlotRecords[i].b20[32];
}

u8 KernelGetSlotByte65(int i) {
    return g_KernelSlotRecords[i].b20[33];
}

u8 KernelGetSlotByte66(int i) {
    return g_KernelSlotRecords[i].b20[34];
}

u8 KernelGetSlotByte67(int i) {
    return g_KernelSlotRecords[i].b20[35];
}

u8 KernelGetSlotByte68(int i) {
    return g_KernelSlotRecords[i].b20[36];
}

u8 KernelGetSlotByte69(int i) {
    return g_KernelSlotRecords[i].b20[37];
}

u8 KernelGetSlotByte70(int i) {
    return g_KernelSlotRecords[i].b20[38];
}

u8 KernelGetSlotByte71(int i) {
    return g_KernelSlotRecords[i].b20[39];
}

u16 KernelGetSlotHalf78(int i) {
    return g_KernelSlotRecords[i].h4E;
}

u16 KernelGetSlotHalf128(int i) {
    return g_KernelSlotRecords[i].h80[0];
}

u16 KernelGetSlotHalf130(int i) {
    return g_KernelSlotRecords[i].h80[1];
}

u16 KernelGetSlotHalf132(int i) {
    return g_KernelSlotRecords[i].h80[2];
}

u8 KernelGetSlotByte136(int i) {
    return g_KernelSlotRecords[i].b88[0];
}

u8 KernelGetSlotByte137(int i) {
    return g_KernelSlotRecords[i].b88[1];
}

u8 KernelGetSlotByte138(int i) {
    return g_KernelSlotRecords[i].b88[2];
}

u8 KernelGetSlotByte139(int i) {
    return g_KernelSlotRecords[i].b88[3];
}
