/* tu_116 0x16ea68-0x16f108: low; unk_16EA68 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"
#include "ffx/yi_map.h"

int func_0016EA68(int chr) {
    return MsGetSaveCommand(chr, 0x3113);
}

int func_0016EA88(int chr) {
    return MsGetSaveCommand(chr, 0x3114);
}

int func_0016EAA8(int chr) {
    return MsGetSaveCommand(chr, 0x3115);
}

int func_0016EAC8(int chr) {
    return MsGetSaveCommand(chr, 0x3116);
}

int func_0016EAE8(int chr) {
    return MsGetSaveCommand(chr, 0x3117);
}

int func_0016EB08(int chr) {
    return MsGetSaveCommand(chr, 0x3118);
}

int func_0016EB28(int chr) {
    return MsGetSaveCommand(chr, 0x3119);
}

int func_0016EB48(int chr) {
    return MsGetSaveCommand(chr, 0x311A);
}

int func_0016EB68(int chr) {
    return MsGetSaveCommand(chr, 0x311B);
}

int func_0016EB88(int chr) {
    return MsGetSaveCommand(chr, 0x311C);
}

/* Character-record accessors: ChrRec1D8 byte getters and text-name getters (Kernel_GetAbilityName(ChrRec1D8.hB2[k])). */

int func_0016EBA8(int chr) {
    return MsGetSaveCommand(chr, 0x311D);
}

int func_0016EBC8(int chr) {
    return MsGetSaveCommand(chr, 0x311E);
}

u8 *func_0016EBE8(int i) {
    return D_0030E0C0[i].pad_198;
}

s32 func_0016EC08(int i) {
    return D_0030E0C0[i].w14;
}

u8 func_0016EC28(int i) {
    return D_0030E0C0[i].b20[0];
}

u8 func_0016EC48(int i) {
    return D_0030E0C0[i].b20[2];
}

u8 func_0016EC68(int i) {
    return D_0030E0C0[i].b20[11];
}

u8 func_0016EC88(int i) {
    return D_0030E0C0[i].b20[12];
}

u8 func_0016ECA8(int i) {
    return D_0030E0C0[i].b20[13];
}

u8 func_0016ECC8(int i) {
    return D_0030E0C0[i].b20[14];
}

u8 func_0016ECE8(int i) {
    return D_0030E0C0[i].b20[15];
}

u8 func_0016ED08(int i) {
    return D_0030E0C0[i].b20[16];
}

u8 func_0016ED28(int i) {
    return D_0030E0C0[i].b20[17];
}

u8 func_0016ED48(int i) {
    return D_0030E0C0[i].b20[18];
}

u8 func_0016ED68(int i) {
    return D_0030E0C0[i].b20[19];
}

u8 func_0016ED88(int i) {
    return D_0030E0C0[i].b20[20];
}

u8 func_0016EDA8(int i) {
    return D_0030E0C0[i].b20[21];
}

u8 func_0016EDC8(int i) {
    return D_0030E0C0[i].b20[22];
}

u8 func_0016EDE8(int i) {
    return D_0030E0C0[i].b20[23];
}

u8 func_0016EE08(int i) {
    return D_0030E0C0[i].b20[24];
}

u8 func_0016EE28(int i) {
    return D_0030E0C0[i].b20[25];
}

u8 func_0016EE48(int i) {
    return D_0030E0C0[i].b20[26];
}

u8 func_0016EE68(int i) {
    return D_0030E0C0[i].b20[27];
}

u8 func_0016EE88(int i) {
    return D_0030E0C0[i].b20[28];
}

u8 func_0016EEA8(int i) {
    return D_0030E0C0[i].b20[29];
}

u8 func_0016EEC8(int i) {
    return D_0030E0C0[i].b20[30];
}

u8 func_0016EEE8(int i) {
    return D_0030E0C0[i].b20[31];
}

u8 func_0016EF08(int i) {
    return D_0030E0C0[i].b20[32];
}

u8 func_0016EF28(int i) {
    return D_0030E0C0[i].b20[33];
}

u8 func_0016EF48(int i) {
    return D_0030E0C0[i].b20[34];
}

u8 func_0016EF68(int i) {
    return D_0030E0C0[i].b20[35];
}

u8 func_0016EF88(int i) {
    return D_0030E0C0[i].b20[36];
}

u8 func_0016EFA8(int i) {
    return D_0030E0C0[i].b20[37];
}

u8 func_0016EFC8(int i) {
    return D_0030E0C0[i].b20[38];
}

u8 func_0016EFE8(int i) {
    return D_0030E0C0[i].b20[39];
}

u16 func_0016F008(int i) {
    return D_0030E0C0[i].h4E;
}

u16 func_0016F028(int i) {
    return D_0030E0C0[i].h80[0];
}

u16 func_0016F048(int i) {
    return D_0030E0C0[i].h80[1];
}

u16 func_0016F068(int i) {
    return D_0030E0C0[i].h80[2];
}

u8 func_0016F088(int i) {
    return D_0030E0C0[i].b88[0];
}

u8 func_0016F0A8(int i) {
    return D_0030E0C0[i].b88[1];
}

u8 func_0016F0C8(int i) {
    return D_0030E0C0[i].b88[2];
}

u8 func_0016F0E8(int i) {
    return D_0030E0C0[i].b88[3];
}
