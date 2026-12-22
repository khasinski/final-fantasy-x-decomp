/* tu_212 0x1e4c30-0x1e4cd0: medium; unk_1E4C30 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

void MsEffectSetCameraBufFloat(u32 i, float v) {
    if (i < 16) {
        g_BtlEffectCameraFloats[i] = v;
    }
}

float MsEffectGetCameraBufFloat(u32 i) {
    float r = 0.0f;
    if (i < 16) {
        r = g_BtlEffectCameraFloats[i];
    }
    return r;
}

void MsEffectSetCameraBuf(u32 i, int v) {
    if (i < 16) {
        g_BtlEffectCameraWords[i] = v;
    }
}

int MsEffectGetCameraBuf(u32 i) {
    int r = 0;
    if (i < 16) {
        r = g_BtlEffectCameraWords[i];
    }
    return r;
}
