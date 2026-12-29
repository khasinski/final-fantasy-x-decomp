#ifndef OVL_09341_EGO_CHR_OVR_H
#define OVL_09341_EGO_CHR_OVR_H

#include "shared/ego/character/effect_character.h"
#include "shared/ego/effect_scheduler.h"
#include "ffx/oef2.h"

/* EgoChrOvr (fog layout, 09341 / 09470): draws a second pass with a height-fog texture. */
typedef struct EgoChrOvr {
    EgoNode node;                   /* 0x00 */
    u8 pad1C[4];
    u8 loadImage[0x60];             /* 0x20: sceGsLoadImage for the palette */
    unsigned long tex0;             /* 0x80: GS register TEX0 of the fog texture */
    EgoChr *chr;                    /* 0x88 */
    EgoStdMat *transform;           /* 0x8C */
    void *mdc;                      /* 0x90: op_mdc_all_make buffer, 0 if not built */
    float fogEdgeY;                 /* 0x94: height where fog begins */
    float fogBlendHeight;           /* 0x98: height range to full fog */
    float fogEdgeYGoal;             /* 0x9C */
    float fogEdgeYStep;             /* 0xA0 */
    float progress;                 /* 0xA4: alpha fade progress, 1 to 0 */
    float step;                     /* 0xA8: 1 / frames */
    u8 *clutData;                   /* 0xAC: 256-color CLUT */
    s16 clutAddress;                /* 0xB0 */
    u16 clutSize16;                 /* 0xB2 */
    u16 flags;                      /* 0xB4: EGO_CHR_OVR_* */
    u16 texMode;                    /* 0xB6 */
    u16 rampWidth;                  /* 0xB8 */
    s16 countdown;                  /* 0xBA: frames it lives */
    u8 clutFormat;                  /* 0xBC */
    u8 padBD[3];
} EgoChrOvr;

enum {
    EGO_CHR_OVR_ENABLED = 1,
    EGO_CHR_OVR_LOAD_TEXTURE = 2,
    EGO_CHR_OVR_FOG_MOVES = 4,
    EGO_CHR_OVR_ALPHA_FADE = 8,
    EGO_CHR_OVR_DONE = 0x10
};

typedef struct EgoChrOvrInit {
    EgoChrOvr *overlay;
    EgoNode *parent;
    EgoChr *chr;
    EgoStdMat *transform;
} EgoChrOvrInit;

typedef struct EgoChrOvrBuildUnchecked {
    EgoChrOvr *overlay;
    void *buffer;
    u32 texBase;
    u32 clutBase;
    s32 mode;
    void *work;
    s32 hide;
    s32 size;
} EgoChrOvrBuildUnchecked;

typedef struct EgoChrOvrTexMode {
    EgoChrOvr *overlay;
    s32 mode;
    u32 *tex0;
} EgoChrOvrTexMode;

typedef struct EgoChrOvrClut {
    EgoChrOvr *overlay;
    Oef2Clut *clut;
} EgoChrOvrClut;

typedef struct EgoChrOvrFadeRange {
    EgoChrOvr *overlay;
    float fogBlendHeight;
    float fogEdgeY;
    float fogEdgeYGoal;
    float fogEdgeYStep;
} EgoChrOvrFadeRange;

typedef struct EgoChrOvrAlphaFade {
    EgoChrOvr *overlay;
    s32 frames;
    u16 rampWidth;
} EgoChrOvrAlphaFade;

typedef struct Ovl09341Scene {
    EgoTask task;                   /* 0x00 */
    u32 state;                      /* 0x18 */
    u8 pad1C[0x0C];
    s32 timer;                      /* 0x28 */
} Ovl09341Scene;

typedef struct EgoChrPos2Local {
    EgoVec base;                    /* 0x00 */
    u8 pad30[0x14];
    u8 mode;                        /* 0x44 */
    u8 pad45[0x0B];
} EgoChrPos2Local;

#if defined(__R5900__)
typedef char EgoChrOvrLayout[
    offsetof(EgoChrOvr, tex0) == 0x80 &&
    offsetof(EgoChrOvr, chr) == 0x88 &&
    offsetof(EgoChrOvr, transform) == 0x8C &&
    offsetof(EgoChrOvr, mdc) == 0x90 &&
    offsetof(EgoChrOvr, fogEdgeY) == 0x94 &&
    offsetof(EgoChrOvr, clutData) == 0xAC &&
    offsetof(EgoChrOvr, clutAddress) == 0xB0 &&
    offsetof(EgoChrOvr, flags) == 0xB4 &&
    offsetof(EgoChrOvr, countdown) == 0xBA &&
    offsetof(EgoChrOvr, clutFormat) == 0xBC &&
    sizeof(EgoChrOvr) == 0xC0 &&
    offsetof(Ovl09341Scene, state) == 0x18 &&
    offsetof(Ovl09341Scene, timer) == 0x28 &&
    offsetof(EgoChrPos2Local, mode) == 0x44 &&
    sizeof(EgoChrPos2Local) == 0x50 ? 1 : -1];
#endif

#endif /* OVL_09341_EGO_CHR_OVR_H */
