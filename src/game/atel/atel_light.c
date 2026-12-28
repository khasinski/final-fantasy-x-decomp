/* tu_068 0x1382e0-0x138588: low; unk_1382E0 (config/tu_map.tsv) */
/* Saves the colors and directions of the scene lights when a battle takes over from the field, and puts them back in
 * the callback at the end of the battle. The two debug print functions for these values are empty. An unrelated
 * helper finds which of the eight love values in the save data is the highest; a script native returns it. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceLightSeparator[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

void AtelDebugPrintLightColor(const char *s, float *v) {
}

void AtelDebugPrintLightDir(const char *s, float *v) {
}

void Atel_SaveLights(void) {
    Sg_LightGetColor(0, g_AtelSavedLightColor0);
    AtelDebugPrintLightColor(g_AtelSavedLightColor0Label, g_AtelSavedLightColor0);
    Sg_LightGetColor(1, g_AtelSavedLightColor1);
    AtelDebugPrintLightColor(g_AtelSavedLightColor1Label, g_AtelSavedLightColor1);
    Sg_LightGetColor(2, g_AtelSavedLightColor2);
    AtelDebugPrintLightColor(g_AtelSavedLightColor2Label, g_AtelSavedLightColor2);
    Sg_LightGetColor(3, g_AtelSavedLightColor3);
    AtelDebugPrintLightColor(g_AtelSavedAmbientColorLabel, g_AtelSavedLightColor3);
    Sg_LightGetDir(0, g_AtelSavedLightDir0);
    AtelDebugPrintLightDir(g_AtelSavedLightDir0Label, g_AtelSavedLightDir0);
    Sg_LightGetDir(1, g_AtelSavedLightDir1);
    AtelDebugPrintLightDir(g_AtelSavedLightDir1Label, g_AtelSavedLightDir1);
    Sg_LightGetDir(2, g_AtelSavedLightDir2);
    AtelDebugPrintLightDir(g_AtelSavedLightDir2Label, g_AtelSavedLightDir2);
    ATEL_TRACE(g_AtelTraceLightSeparator);
}

void Atel_RestoreLights(void) {
    Sg_LightSetColor(0, g_AtelSavedLightColor0);
    AtelDebugPrintLightColor(g_AtelSavedLightColor0Label, g_AtelSavedLightColor0);
    Sg_LightSetColor(1, g_AtelSavedLightColor1);
    AtelDebugPrintLightColor(g_AtelSavedLightColor1Label, g_AtelSavedLightColor1);
    Sg_LightSetColor(2, g_AtelSavedLightColor2);
    AtelDebugPrintLightColor(g_AtelSavedLightColor2Label, g_AtelSavedLightColor2);
    Sg_LightSetColor(3, g_AtelSavedLightColor3);
    AtelDebugPrintLightColor(g_AtelSavedAmbientColorLabel, g_AtelSavedLightColor3);
    Sg_LightSetDir(0, g_AtelSavedLightDir0);
    AtelDebugPrintLightDir(g_AtelSavedLightDir0Label, g_AtelSavedLightDir0);
    Sg_LightSetDir(1, g_AtelSavedLightDir1);
    AtelDebugPrintLightDir(g_AtelSavedLightDir1Label, g_AtelSavedLightDir1);
    Sg_LightSetDir(2, g_AtelSavedLightDir2);
    AtelDebugPrintLightDir(g_AtelSavedLightDir2Label, g_AtelSavedLightDir2);
    ATEL_TRACE(g_AtelTraceLightSeparator);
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
