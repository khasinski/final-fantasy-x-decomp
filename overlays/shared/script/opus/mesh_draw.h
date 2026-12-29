#ifndef FFX_P3_OVERLAY_H
#define FFX_P3_OVERLAY_H

/* Shared effect-draw library (opus / opps_mdc_init users) linked into ~131 battle-effect overlays. */

#include "common.h"
#include "ffx/types.h"

#include "shared/draw/mesh/screen_dome_mesh.h"

#include "shared/draw/dissolve/triangle_fade_pool.h"

/* A line of the picture from the centre of the screen to a point of its border. */
typedef struct OpusEdgeLine {
    float centerX;
    float centerY;
    int centerZ;
    u8 pad0C[4];
    float borderX;              /* 0x10 */
    float borderY;
    int borderZ;
    u8 pad1C[4];
    u32 centerColor;            /* 0x20 */
    u32 borderColor;
    u8 pad28[8];
    float centerU;              /* 0x30: texture coordinates */
    float centerV;
    float borderU;
    float borderV;
    int unused40;
    int unused44;
    float progress;             /* 0x48: moves the texture of the inner end from the centre to the border */
    float progressStep;
    float borderProgress;       /* counted, but not used by the drawing */
    float borderProgressStep;
} OpusEdgeLine;

#define OPUS_EDGE_LINES 0x740   /* 2 * 512 + 2 * 416 points of the border */

typedef struct OpusEdgeLines {
    int unused00;
    u8 pad04[0x1C];
    OpusEdgeLine lines[OPUS_EDGE_LINES]; /* 0x20 */
} OpusEdgeLines;

float op_random_p(float range);
int op_mdc_triangle_count(void *res);
void op_md_list_bounds(void *res, void *view, void *min, void *max);
void *op_spr_alloc(int size);         /* scratch alloc */
void op_spr_free(int size);           /* scratch free */

ScriptSub *opus_no_get(OpusPool *pool, ScriptSub *sub, short id);
void *opus_local_get(ScriptThread *th, ScriptSub *sub);

/* F1-internal */
void opus_ring_wave_draw(OpusPool *pool, ScriptSub *sub, ScriptSub *ring, int *texture, s16 *lights, void *model,
                         void *local, void *screen);

#endif /* FFX_P3_OVERLAY_H */
