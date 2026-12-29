#ifndef OVERLAYS_TYPES_SPAWNTBL_H
#define OVERLAYS_TYPES_SPAWNTBL_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    Vec4 pos;
    float f10;
    float f14;
    int w18;
    int w1C;
} SpawnTbl;

#endif
