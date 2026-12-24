/* tu_147 0x190e38-0x190f20: medium; rcbgAnime (config/tu_map.tsv) */
/* Frame list of the animation of a background layer: set up at normal speed, free, and change the number of frames,
 * with new frames cleared. rcbgLoad.c fills the list from the map data; the animation is stepped in rcbgDebug.c. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

void rcbgAnimeInit(R2Anim *a) {
    memset(a, 0, sizeof(R2Anim));
    a->speed = 0x100;
}

void rcbgLayerAnimeFini(R2Anim *a) {
    if (a->frames != 0) {
        _rcFree(a->frames);
        a->frames = 0;
    }
}

void rcbgAnimeSetDataCnt(R2Anim *a, int n) {
    a->frames = _rcRealloc(a->frames, n * 4, g_RcbgAnimeSrcFileName, 0x2B);
    if (a->n < n) {
        int size = (n - a->n) * 4;

        memset(a->frames + a->n, 0, size);
    }
    a->n = n;
}
