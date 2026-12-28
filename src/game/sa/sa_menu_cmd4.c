/* tu_114 0x16e478-0x16e8c8: low; unk_16E478 (config/tu_map.tsv) */
/* Getters of the help menu (to_1691C8.c), which calls them through its table of condition functions to test values
 * and fill in texts. All but two tell whether a character has learned one fixed command; the ids here go from 0x30CC
 * to 0x30EA. The last two return the gil cost of a record of the menu and the gil that is left after paying it. */
#include "common.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

int KernelSaveCommand_30cc(int chr) {
    return MsGetSaveCommand(chr, 0x30CC);
}

int KernelSaveCommand_30cd(int chr) {
    return MsGetSaveCommand(chr, 0x30CD);
}

int KernelSaveCommand_30ce(int chr) {
    return MsGetSaveCommand(chr, 0x30CE);
}

int KernelSaveCommand_30cf(int chr) {
    return MsGetSaveCommand(chr, 0x30CF);
}

int KernelSaveCommand_30d0(int chr) {
    return MsGetSaveCommand(chr, 0x30D0);
}

int KernelSaveCommand_30d1(int chr) {
    return MsGetSaveCommand(chr, 0x30D1);
}

int KernelSaveCommand_30d2(int chr) {
    return MsGetSaveCommand(chr, 0x30D2);
}

int KernelSaveCommand_30d3(int chr) {
    return MsGetSaveCommand(chr, 0x30D3);
}

int KernelSaveCommand_30d4(int chr) {
    return MsGetSaveCommand(chr, 0x30D4);
}

int KernelSaveCommand_30d5(int chr) {
    return MsGetSaveCommand(chr, 0x30D5);
}

int KernelSaveCommand_30d6(int chr) {
    return MsGetSaveCommand(chr, 0x30D6);
}

int KernelSaveCommand_30d7(int chr) {
    return MsGetSaveCommand(chr, 0x30D7);
}

int KernelSaveCommand_30d8(int chr) {
    return MsGetSaveCommand(chr, 0x30D8);
}

int KernelSaveCommand_30d9(int chr) {
    return MsGetSaveCommand(chr, 0x30D9);
}

int KernelSaveCommand_30da(int chr) {
    return MsGetSaveCommand(chr, 0x30DA);
}

int KernelSaveCommand_30db(int chr) {
    return MsGetSaveCommand(chr, 0x30DB);
}

int KernelSaveCommand_30dc(int chr) {
    return MsGetSaveCommand(chr, 0x30DC);
}

int KernelSaveCommand_30dd(int chr) {
    return MsGetSaveCommand(chr, 0x30DD);
}

int KernelSaveCommand_30de(int chr) {
    return MsGetSaveCommand(chr, 0x30DE);
}

int KernelSaveCommand_30df(int chr) {
    return MsGetSaveCommand(chr, 0x30DF);
}

int KernelSaveCommand_30e0(int chr) {
    return MsGetSaveCommand(chr, 0x30E0);
}

int KernelSaveCommand_30e1(int chr) {
    return MsGetSaveCommand(chr, 0x30E1);
}

int KernelSaveCommand_30e2(int chr) {
    return MsGetSaveCommand(chr, 0x30E2);
}

int KernelSaveCommand_30e3(int chr) {
    return MsGetSaveCommand(chr, 0x30E3);
}

int KernelSaveCommand_30e4(int chr) {
    return MsGetSaveCommand(chr, 0x30E4);
}

int KernelSaveCommand_30e5(int chr) {
    return MsGetSaveCommand(chr, 0x30E5);
}

int KernelSaveCommand_30e6(int chr) {
    return MsGetSaveCommand(chr, 0x30E6);
}

int KernelSaveCommand_30e7(int chr) {
    return MsGetSaveCommand(chr, 0x30E7);
}

int KernelSaveCommand_30e8(int chr) {
    return MsGetSaveCommand(chr, 0x30E8);
}

int KernelSaveCommand_30e9(int chr) {
    return MsGetSaveCommand(chr, 0x30E9);
}

int KernelSaveCommand_30ea(int chr) {
    return MsGetSaveCommand(chr, 0x30EA);
}

s32 KernelGetSlotGilCost(int i) {
    return g_KernelSlotRecords[i].gilCost;
}

s32 KernelGilAfter(int i) {
    s32 remaining = MsGetGIL() - g_KernelSlotRecords[i].gilCost;

    if (remaining < 0) {
        remaining = 0;
    }
    return remaining;
}
