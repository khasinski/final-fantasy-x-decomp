/* tu_115 0x16e8c8-0x16ea68: low; unk_16E8C8 (config/tu_map.tsv) */
/* Getters of the help menu (to_1691C8.c), which calls them through its table of condition functions to test values
 * and fill in texts. Each one tells whether a character has learned one fixed command; the ids here are, with gaps,
 * from 0x30FF to 0x3120. */
#include "common.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"

int KernelSaveCommand_30ff(int chr) {
    return MsGetSaveCommand(chr, 0x30FF);
}

int KernelSaveCommand_3100(int chr) {
    return MsGetSaveCommand(chr, 0x3100);
}

int KernelSaveCommand_3101(int chr) {
    return MsGetSaveCommand(chr, 0x3101);
}

int KernelSaveCommand_3102(int chr) {
    return MsGetSaveCommand(chr, 0x3102);
}

int KernelSaveCommand_3103(int chr) {
    return MsGetSaveCommand(chr, 0x3103);
}

int KernelSaveCommand_3104(int chr) {
    return MsGetSaveCommand(chr, 0x3104);
}

int KernelSaveCommand_3105(int chr) {
    return MsGetSaveCommand(chr, 0x3105);
}

int KernelSaveCommand_3106(int chr) {
    return MsGetSaveCommand(chr, 0x3106);
}

int KernelSaveCommand_3107(int chr) {
    return MsGetSaveCommand(chr, 0x3107);
}

int KernelSaveCommand_3108(int chr) {
    return MsGetSaveCommand(chr, 0x3108);
}

int KernelSaveCommand_3109(int chr) {
    return MsGetSaveCommand(chr, 0x3109);
}

int KernelSaveCommand_311f(int chr) {
    return MsGetSaveCommand(chr, 0x311F);
}

int KernelSaveCommand_3120(int chr) {
    return MsGetSaveCommand(chr, 0x3120);
}
