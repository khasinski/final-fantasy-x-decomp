/* tu_067 0x138220-0x1382e0: medium; ~Tk (config/tu_map.tsv) */
/* Holds the text speed factor of the message windows: one value for the normal and one for the English text, both 2.0
 * at start. An event script native changes it, and the text scroll of the message windows multiplies the speed of the
 * text with it. Early builds select English from the saved language and the current language. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifndef FFX_MSG_LEGACY
int TkGetAsiaMode(void) {
#ifdef FFX_TARGET_JP_INTL
    /* The disc query returns -1 for Asia mode. Scripts expect 1. */
    return MsGetAsiaMode() != 0;
#else
    return MsGetAsiaMode();
#endif
}
#endif

#ifndef FFX_TARGET_JP
int TkGetSaveConfigEnglish(void) {
#ifdef FFX_MSG_EARLY
    int english = 0;

    if (TkGetSavedLang() == 0) {
        english = FFXGetLang() == 1;
    }
    return english;
#else
    return MsGetSaveConfigEnglish();
#endif
}
#endif

#ifndef FFX_MSG_LEGACY
void TkInitMessageSpeed(void) {
    int i;

    for (i = 1; i >= 0; i--) {
        g_TkMessageSpeed[i] = 2.0f;
    }
}

float TkGetMessageSpeed(int i) {
    i = i != 0;
    return g_TkMessageSpeed[i];
}

void TkSetMessageSpeed(int i, float v) {
    i = i != 0;
    g_TkMessageSpeed[i] = v;
}
#endif
