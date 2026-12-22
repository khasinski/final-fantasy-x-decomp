#ifndef FFX_GS_ENV_H
#define FFX_GS_ENV_H

#include "ffx/types.h"

typedef union {
    GsAdPacket ad;
    u_long128 quad;
    s32 words[4];
} GsEnvEntry;

/* The two packets use the same GS context with different Z write masks. */
typedef struct {
    OpChain10 dma;
    Qword gif;
    GsEnvEntry frame;
    GsEnvEntry zbuf;
    GsEnvEntry xyoffset;
    GsEnvEntry scissor;
    GsEnvEntry test;
    GsEnvEntry tex1;
    GsEnvEntry texa;
    GsEnvEntry clamp;
    GsEnvEntry fogcol;
} GsEnvPacket;

/* Read a complete A+D pair through a quadword pointer to preserve the
 * load order relative to stores into the outgoing packet. */
static inline u_long128 gsEnvQuad(const GsEnvEntry *entry)
{
    const u_long128 *quad = &entry->quad;
    return *quad;
}

extern GsEnvPacket g_AbmapGsEnvPacket; /* Sphere Grid copy */
extern GsEnvPacket g_GsEnvInitPacket;
extern GsEnvPacket g_OpMdGsEnvPacket;

#endif
