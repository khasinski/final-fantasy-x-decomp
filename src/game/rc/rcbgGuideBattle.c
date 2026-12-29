/* tu_153 0x197cd8-0x197cf8: low; unk_197CD8 (config/tu_map.tsv) */
/* Saves the view height limit of the minimap when a battle begins and puts it back when the battle ends. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void rcbgGuideBattleBegin(struct RcbgGuide *sub) {
    g_GuideSavedLimit = sub->maxCameraHeight;
}

void rcbgGuideBattleEnd(struct RcbgGuide *sub) {
    sub->maxCameraHeight = g_GuideSavedLimit;
}
