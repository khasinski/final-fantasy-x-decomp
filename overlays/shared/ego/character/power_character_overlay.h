#ifndef FFX_09622_EGO_CHR_OVR_H
#define FFX_09622_EGO_CHR_OVR_H

#include "shared/ego/task_and_control_init.h"
#include "ffx/oef2.h"

/* The model of a character, drawn a second time over it. */
typedef struct EgoChrOvr {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 matrix[4];        /* 0x20 local matrix of the parts for the reflection */
    int unk60, unk64;           /* 0x60 see EgoChrOvr_set_tex_mode */
    EgoChr *source;             /* 0x68 */
    EgoStdMat *transform;       /* 0x6C */
    Oef2Texture *texture;       /* 0x70 */
    void *model;                /* 0x74 parts, see EgoChrOvr_build_mdc */
    u32 color;                  /* 0x78 red, green, blue and alpha as bytes, 0x80 = unchanged */
    float unk7C, unk80, unk84, unk88; /* 0x7C see EgoChrOvr_set_fade_range */
    float alphaFade, alphaRate; /* 0x8C */
    int unk94;                  /* 0x94 see EgoChrOvr_set_blend_params */
    int offsetU, offsetV;       /* 0x98 of the texture, 16.16 */
    u16 unkA0, unkA2;           /* 0xA0 see EgoChrOvr_set_blend_params */
    u16 flags;                  /* 0xA4 4: fade range, 8: alpha fade, 0x10: remove after the next draw */
    u16 texMode;                /* 0xA6 */
    u16 unkA8;                  /* 0xA8 see EgoChrOvr_start_alpha_fade */
    s16 delay;                  /* 0xAA frames until it is drawn */
    u8 unkAC;                   /* 0xAC see EgoChrOvr_set_blend_params */
} EgoChrOvr;

#if defined(__R5900__)
typedef char EgoChrOvrLayout[
    offsetof(EgoChrOvr, source) == 0x68 &&
    offsetof(EgoChrOvr, alphaFade) == 0x8C &&
    offsetof(EgoChrOvr, unkAC) == 0xAC ? 1 : -1];
#endif

#endif
