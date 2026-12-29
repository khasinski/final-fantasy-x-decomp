#ifndef FFX_09622_EGO_CHR_OVR_H
#define FFX_09622_EGO_CHR_OVR_H

#include "shared/ego/task_and_control_init.h"
#include "ffx/oef2.h"

/* The model of a character, drawn a second time over it. */
typedef struct EgoChrOvr {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 matrix[4];        /* 0x20 local matrix of the parts for the reflection */
    u32 tex0[2];                /* 0x60 GS register TEX0 of the texture */
    EgoChr *source;             /* 0x68 */
    EgoStdMat *transform;       /* 0x6C */
    Oef2Texture *texture;       /* 0x70 */
    void *model;                /* 0x74 parts, see EgoChrOvr_build_mdc */
    u32 color;                  /* 0x78 red, green, blue and alpha as bytes, 0x80 = unchanged */
    float fogEdgeY;             /* 0x7C height where the fog begins */
    float fogBlendHeight;       /* 0x80 height range to full fog */
    float fogEdgeYGoal;         /* 0x84 */
    float fogEdgeYStep;         /* 0x88 */
    float alphaFade, alphaRate; /* 0x8C */
    u32 clutData;               /* 0x94 palette of the effect file, an address */
    int offsetU, offsetV;       /* 0x98 of the texture, 16.16 */
    u16 clutAddress, clutSize16; /* 0xA0 */
    u16 flags;                  /* 0xA4 4: fade range, 8: alpha fade, 0x10: remove after the next draw */
    u16 texMode;                /* 0xA6 */
    u16 rampWidth;              /* 0xA8 of the alpha fade */
    s16 delay;                  /* 0xAA frames until it is drawn */
    u8 clutFormat;              /* 0xAC */
} EgoChrOvr;

#if defined(__R5900__)
typedef char EgoChrOvrLayout[
    offsetof(EgoChrOvr, source) == 0x68 &&
    offsetof(EgoChrOvr, alphaFade) == 0x8C &&
    offsetof(EgoChrOvr, clutFormat) == 0xAC ? 1 : -1];
#endif

#endif
