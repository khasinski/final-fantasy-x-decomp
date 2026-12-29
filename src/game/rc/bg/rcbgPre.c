/* tu_156 0x198cd8-0x198f10: medium; rcbgPre (config/tu_map.tsv) */
/* Creates and frees the root record of the map background, with its scenes and a 64 KB buffer for the draw packets of
 * the layers, which rcbgScene.c selects and the layer drawing in rcbgDebug.c fills. When a map has no background
 * data, it makes one empty scene instead, so that rcbgMain.c has a place for its objects. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"

void rcbgPreInit(void) {
    RcbgPre *core;

    rcbgPreFini();
    core = _rcCalloc(1, 0x14, g_RcbgPreSrcFileName, 0x23);
    if (g_pMainWork != 0) {
        g_pMainWork->core = core;
    }
    core->packetBuffer = _rcAlloc(0x10000, g_RcbgPreSrcFileName, 0x26);
}

void rcbgPreFini(void)
{
    RcbgPre *core;
    int i;

    core = RCBG_PRE();
    if (core != 0) {
        for (i = 0; i < core->npool; i++) {
            rcbgSceneFini(&core->pools[i]);
        }
        if (core->pools != 0) {
            _rcFree(core->pools);
            core->pools = 0;
        }
        if (core->packetBuffer != 0) {
            _rcFree(core->packetBuffer);
            core->packetBuffer = 0;
        }
        if (RCBG_PRE() != 0) {
            _rcFree(g_pMainWork->core);
            g_pMainWork->core = 0;
        }
        MsSetCameraMatrix(1024.0f, 0, 0, 0, 0, 0);
    }
}

void rcbgPreDummyInit(void) {
    RcbgPre *core = 0;

    if (g_pMainWork) {
        core = g_pMainWork->core;
    }
    if (core == 0) {
        core = _rcCalloc(1, 0x14, g_RcbgPreSrcFileName, 0x4D);
        if (g_pMainWork) {
            g_pMainWork->core = core;
        }
    }
    if (core->npool == 0) {
        core->npool = 1;
        core->pools = _rcAlloc(sizeof(RcbgScene), g_RcbgPreSrcFileName, 0x54);
        rcbgSceneInit(core->pools);
        core->pool = core->pools;
    }
}
