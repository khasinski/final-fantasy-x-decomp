#ifndef FFX_MAP_TEXTURE_THREAD_H
#define FFX_MAP_TEXTURE_THREAD_H

#include "ffx/op_trail.h"

/* The map command reads a TEX0 value from four halfwords at the start
 * of the command result, before building the rest of the draw request. */
typedef union {
    ScriptThread thread;
    u16 half[4];
    u64 tex0;
} MapTextureThread;

#if defined(__R5900__)
typedef char MapTextureThreadLayout[
    offsetof(MapTextureThread, thread) == 0 &&
    offsetof(ScriptThread, result) == 0 &&
    offsetof(ScriptThread, flags) == 0x21A &&
    offsetof(ScriptThread, pool.heap) == 0x3A8 &&
    offsetof(ScriptSub, work) == 0xBC &&
    sizeof(OpImageTransfer) == 0x0E ? 1 : -1];
#endif

#endif
