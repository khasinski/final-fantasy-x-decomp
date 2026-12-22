/* tu_068 0x1382e0-0x138588: low; unk_1382E0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void AtelDebugPrintLightColor(const char *s, float *v) {
}

void AtelDebugPrintLightDir(const char *s, float *v) {
}

void Atel_SaveLights(void) {
    Sg_LightGetColor(0, D_0058E5C0);
    AtelDebugPrintLightColor(D_0056A650, D_0058E5C0);
    Sg_LightGetColor(1, D_0058E5D0);
    AtelDebugPrintLightColor(D_0056A658, D_0058E5D0);
    Sg_LightGetColor(2, D_0058E5E0);
    AtelDebugPrintLightColor(D_0056A660, D_0058E5E0);
    Sg_LightGetColor(3, D_0058E5F0);
    AtelDebugPrintLightColor(D_0056A668, D_0058E5F0);
    Sg_LightGetDir(0, D_0058E600);
    AtelDebugPrintLightDir(D_0056A670, D_0058E600);
    Sg_LightGetDir(1, D_0058E610);
    AtelDebugPrintLightDir(D_0056A678, D_0058E610);
    Sg_LightGetDir(2, D_0058E620);
    AtelDebugPrintLightDir(D_0056A680, D_0058E620);
}

void Atel_RestoreLights(void) {
    Sg_LightSetColor(0, D_0058E5C0);
    AtelDebugPrintLightColor(D_0056A650, D_0058E5C0);
    Sg_LightSetColor(1, D_0058E5D0);
    AtelDebugPrintLightColor(D_0056A658, D_0058E5D0);
    Sg_LightSetColor(2, D_0058E5E0);
    AtelDebugPrintLightColor(D_0056A660, D_0058E5E0);
    Sg_LightSetColor(3, D_0058E5F0);
    AtelDebugPrintLightColor(D_0056A668, D_0058E5F0);
    Sg_LightSetDir(0, D_0058E600);
    AtelDebugPrintLightDir(D_0056A670, D_0058E600);
    Sg_LightSetDir(1, D_0058E610);
    AtelDebugPrintLightDir(D_0056A678, D_0058E610);
    Sg_LightSetDir(2, D_0058E620);
    AtelDebugPrintLightDir(D_0056A680, D_0058E620);
}

int AtelGetMaxLoveParamIndex(void) {
    int best = 0;
    int max = -1;
    int *p = TkGetSaveEventAddress()->loveParams;
    int i;

    for (i = 0; i < 8; i++, p++) {
        if (*p > max) {
            max = *p;
            best = i;
        }
    }
    return best;
}
