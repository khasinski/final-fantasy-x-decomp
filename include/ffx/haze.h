#ifndef FFX_HAZE_H
#define FFX_HAZE_H

#include "ffx/types.h"

/* Shared by the script and particle haze renderers. The setup pass loads
 * the vector into VU0 after its fourth lane has been reused for flags. */
typedef struct KeHazeArg {
    float pos[4];
    float color[4];
    void *tbl;
    u8 *out;
    void *mtx;
    s32 depth;
    float offset[4];
    u64 tex0;
    u64 scissor;
    u64 xyoffset;
    float width;
    float height;
} KeHazeArg;

void KeHaze_InitDrawRegs(KeHazeArg *a);
int KeHaze_MkGifPk(KeHazeArg *arg);

#endif
