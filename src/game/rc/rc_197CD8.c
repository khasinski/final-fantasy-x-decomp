/* tu_153 0x197cd8-0x197cf8: low; unk_197CD8 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void rcbgGuideBattleBegin(struct RcbgGuide *sub) {
    g_GuideSavedLimit = sub->f6C;
}

void rcbgGuideBattleEnd(struct RcbgGuide *sub) {
    sub->f6C = g_GuideSavedLimit;
}
