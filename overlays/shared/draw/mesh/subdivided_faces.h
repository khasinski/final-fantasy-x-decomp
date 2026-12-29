#ifndef FFX_09044_OPUS_SUBDIV_H
#define FFX_09044_OPUS_SUBDIV_H

#include "common.h"

/* OVL_SPLIT_TRIANGLE_6 emits six records for each source face. The draw
 * pass sets fading and the orbit emitter uses the centre of those triangles. */
typedef struct OpusSubdivTriangle {
    unsigned long long tex0;
    u8 pad08;
    s8 fading;
    u8 pad0A[6];
    u8 uv0[0x0C];
    s8 alpha0;
    u8 pad1D[3];
    u8 uv1[0x0C];
    s8 alpha1;
    u8 pad2D[3];
    u8 uv2[0x0C];
    s8 alpha2;
    u8 pad3D[3];
    u_long128 v0;
    u_long128 v1;
    u_long128 v2;
    float center[4];
} OpusSubdivTriangle; /* size 0x80 */

typedef struct OpusSubdivMesh {
    u16 count;
    u8 pad02[0x1E];
    float min[4];
    float max[4];
    OpusSubdivTriangle ents[1];
} OpusSubdivMesh;

#if defined(_R5900) || defined(__R5900__)
typedef char OpusSubdivLayout[
    sizeof(OpusSubdivTriangle) == 0x80 &&
    offsetof(OpusSubdivTriangle, center) == 0x70 &&
    offsetof(OpusSubdivMesh, ents) == 0x40 ? 1 : -1];
#endif

#endif
