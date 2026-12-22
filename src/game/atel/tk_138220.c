/* tu_067 0x138220-0x1382e0: medium; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

int TkGetAsiaMode(void) {
    return MsGetAsiaMode();
}

int TkGetSaveConfigEnglish(void) {
    return MsGetSaveConfigEnglish();
}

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
