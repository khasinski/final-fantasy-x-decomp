#ifndef FFX_ID_MAP_H
#define FFX_ID_MAP_H

#include "ffx/types.h"

typedef struct GuideVtx {
    s16 x, y, z, pad6;
} GuideVtx;

typedef struct GuideTri {
    s16 v[3];
    s16 neighbor[3]; /* edges 01, 12, 20. A boundary has no neighbor (-1). */
    u32 surface;     /* low 7 bits select the surface, bits 17..31 hold RGB555 */
} GuideTri;

typedef struct GuideGrp {
    u8 pad0[8];
    s16 ntri;
    u8 padA[2];
    u32 tri; /* GuideTri[ntri] */
} GuideGrp;

/* The loader relocates the addresses of the vertex, group and triangle arrays in place, read them with DISC_PTR. */
typedef struct GuideSrc {
    u32 base;
    s16 version;
    s16 ngrp;
    u8 pad8[2];
    s16 nvtx;
    float scale;
    u8 pad10[8];
    u32 vtx; /* GuideVtx[nvtx] */
    u32 grp; /* GuideGrp[ngrp] */
} GuideSrc;

#endif
